// 公共模块：启动 Chromium（持久化 profile）、登录态复用、GraphQL 调用、截图。
// 所有运行产物都放在 tools/leetcode-capture/data/ 下，删掉这个目录等于"重置"。
import { chromium } from 'playwright';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'url';

const HERE = path.dirname(fileURLToPath(import.meta.url));
export const DIR = path.join(HERE, 'data');
export const PROFILE = path.join(DIR, 'profile');
export const COOKIES = path.join(DIR, 'cookies.json');
export const DATA = path.join(DIR, 'data.json');
export const CHAPTERS = path.join(DIR, 'chapters.json');
// 截图默认输出到仓库根目录的"数据结构刷题截图/"
export const OUT = process.env.LC_OUT || path.join(HERE, '..', '..', '数据结构刷题截图');

export const SITE = process.env.LC_SITE || 'https://leetcode.cn';
export const sleep = ms => new Promise(r => setTimeout(r, ms));
export const log = (...a) => console.log(new Date().toISOString().slice(11, 19), ...a);

/** 展开"查看更多"、调整视口用的样式（对力扣提交详情页） */
const EXPAND_CSS = `
  div.overflow-hidden.rounded-lg.bg-fill-quaternary { height: auto !important; max-height: none !important; padding-bottom: 12px !important; }
  div.absolute.flex.cursor-pointer { display: none !important; }
`;

/**
 * 打开浏览器。会复用 data/profile 里的 profile，并尝试恢复 data/cookies.json。
 * 力扣的 LEETCODE_SESSION 是会话 cookie，浏览器一关就没了，所以必须靠 cookies.json 续命。
 */
export async function open({ headless = false, width = 1440, height = 1000, dpr = 2 } = {}) {
  fs.mkdirSync(DIR, { recursive: true });
  const ctx = await chromium.launchPersistentContext(PROFILE, {
    headless,
    viewport: { width, height },
    deviceScaleFactor: dpr,
    locale: 'zh-CN',
    timezoneId: 'Asia/Shanghai',
    args: ['--disable-blink-features=AutomationControlled']
  });
  const page = ctx.pages()[0] ?? (await ctx.newPage());

  if (fs.existsSync(COOKIES)) {
    try {
      const { cookies } = JSON.parse(fs.readFileSync(COOKIES, 'utf8'));
      await ctx.addCookies(cookies);
      log(`恢复 cookies ${cookies.length} 条`);
    } catch (e) { log('cookies 恢复失败：', e.message); }
  }

  await page.goto(SITE + '/', { waitUntil: 'domcontentloaded', timeout: 60000 });
  return { ctx, page };
}

/** 调 GraphQL（自动重试）。失败返回 null。 */
export async function gql(page, query, variables = {}, tries = 5) {
  for (let i = 1; i <= tries; i++) {
    const r = await page.evaluate(async ({ q, v }) => {
      const res = await fetch('/graphql/', {
        method: 'POST',
        credentials: 'include',
        headers: { 'content-type': 'application/json' },
        body: JSON.stringify({ query: q, variables: v })
      });
      const t = await res.text();
      let j = null;
      try { j = JSON.parse(t); } catch {}
      return { status: res.status, json: j, text: j ? null : t.slice(0, 200) };
    }, { q: query, v: variables });
    if (r.status === 200 && r.json && !r.json.errors) return r.json.data;
    log(`gql 重试 ${i}/${tries}`, JSON.stringify(r.json?.errors || r.text || '').slice(0, 160));
    await sleep(1500 * i);
  }
  return null;
}

export async function whoAmI(page) {
  const d = await gql(page, 'query { userStatus { isSignedIn username realName userSlug } }', {}, 3);
  return d?.userStatus || null;
}

export async function saveCookies(ctx) {
  const st = await ctx.storageState();
  fs.mkdirSync(DIR, { recursive: true });
  fs.writeFileSync(COOKIES, JSON.stringify({ cookies: st.cookies }, null, 2), 'utf8');
  log('cookies 已保存到 data/cookies.json');
}

/** 没有登录态就打开登录页，等人扫码，最长等 10 分钟。 */
export async function ensureLogin(page, ctx, minutes = 10) {
  let me = await whoAmI(page);
  if (me?.isSignedIn) { log('登录态有效：', me.username); return me; }

  log('需要登录 —— 在弹出的 Chromium 窗口里登录（扫码或账号密码）');
  await page.goto(SITE + '/accounts/login/?next=%2F', { waitUntil: 'domcontentloaded' }).catch(() => {});
  const deadline = Date.now() + minutes * 60 * 1000;
  let n = 0;
  while (Date.now() < deadline) {
    await sleep(3000); n++;
    if (n % 4 === 0) {
      me = await whoAmI(page);
      if (me?.isSignedIn) {
        log('登录成功：', me.username);
        await saveCookies(ctx);
        return me;
      }
      log(`等待登录 ${n * 3}s`);
    }
  }
  throw new Error('登录超时');
}

export { EXPAND_CSS };

/**
 * 截一道题：提交记录 → 点最新一条通过 → 切回"题目描述" → 展开代码 → 按代码高度调整视口 → 截图。
 * 返回 {title, h, lines, ac}
 */
export async function captureProblem(page, slug, { width = 1440 } = {}) {
  await page.setViewportSize({ width, height: 1000 });
  await page.goto(`${SITE}/problems/${slug}/submissions/`, { waitUntil: 'domcontentloaded', timeout: 45000 });
  try { await page.waitForLoadState('networkidle', { timeout: 12000 }); } catch {}
  await sleep(900);

  // 点第一条"通过"的提交，右栏会加载提交详情和代码
  const row = page.locator('div.truncate.text-green-s').first();
  if (await row.count()) {
    await row.click().catch(() => {});
    await sleep(1900);
  }

  // 左栏切回"题目描述"，这样标题和"已解答"标记都在
  const tab = page.locator('.flexlayout__tab_button').filter({ hasText: '题目描述' }).first();
  const b = await tab.boundingBox();
  if (b) { await page.mouse.click(b.x + b.width / 2, b.y + b.height / 2); await sleep(1200); }

  await page.addStyleTag({ content: EXPAND_CSS });

  // 视口高度贴合代码块底部（多轮微调，防止 resize 后重排又裁掉）
  const pickCode = () => page.evaluate(() => {
    const c = [...document.querySelectorAll('pre code')]
      .map(e => ({ e, r: e.getBoundingClientRect() }))
      .filter(o => o.r.x > 700 && o.r.height > 40)
      .sort((a, b) => b.r.height - a.r.height)[0]?.e;
    if (!c) return null;
    const r = c.getBoundingClientRect();
    return { bottom: Math.round(r.bottom), lines: (c.innerText || '').split('\n').length };
  });

  let h = 900, m = null;
  for (let i = 0; i < 4; i++) {
    m = await pickCode();
    if (!m) break;
    const target = Math.max(720, Math.min(2200, m.bottom + 60));
    h = target;
    await page.setViewportSize({ width, height: target });
    await sleep(420);
    await page.evaluate(() => window.scrollTo(0, 0));
    const after = await pickCode();
    if (after && after.bottom + 20 <= target) { m = after; break; }
  }

  const title = (await page.title()).replace(/\s*-\s*力扣.*$/, '').replace(/^\d+\.\s*/, '')
    .replace(/[\\/:*?"<>|]/g, '_').replace(/\s+/g, ' ').trim();
  const ac = await page.evaluate(() => /已解答/.test(document.body.innerText));
  return { title, h, lines: m?.lines ?? 0, ac };
}
