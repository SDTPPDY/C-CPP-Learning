// 第三步：按章节批量截图 → 数据结构刷题截图/<章节>/<序号>_<题名>.png
// 用法：
//   node step3_shots.mjs                 全部章节
//   node step3_shots.mjs --chapter=图    只跑某一章
//   node step3_shots.mjs --limit=3       只为调试跑前 3 题
import fs from 'node:fs';
import path from 'node:path';
import { open, ensureLogin, captureProblem, log, sleep, CHAPTERS, DATA, OUT } from './lc_core.mjs';

const arg = k => (process.argv.find(a => a.startsWith(`--${k}=`)) || '').split('=').slice(1).join('=') || '';
const ONLY = arg('chapter');
const LIMIT = Number(arg('limit') || 0);
const WIDTH = 1440;

const data = JSON.parse(fs.readFileSync(DATA, 'utf8'));
const chapters = JSON.parse(fs.readFileSync(CHAPTERS, 'utf8'));
const bySlug = new Map(data.problems.map(p => [p.slug, p]));

fs.mkdirSync(OUT, { recursive: true });
const { ctx, page } = await open({ width: WIDTH });
await ensureLogin(page, ctx);
await page.emulateMedia({ colorScheme: 'dark' }); // 深色主题，截图更好看

const manifest = [];
let done = 0;

for (const [chapter, slugs] of Object.entries(chapters)) {
  if (ONLY && chapter !== ONLY) continue;
  const dir = path.join(OUT, chapter);
  fs.mkdirSync(dir, { recursive: true });
  log(`== ${chapter}（${slugs.length} 题）`);

  let i = 0;
  for (const slug of slugs) {
    if (LIMIT && done >= LIMIT) break;
    done++;
    i++;
    const p = bySlug.get(slug);
    const name = `${String(i).padStart(2, '0')}_${p?.title || slug}.png`;
    const file = path.join(dir, name);

    // 断点续跑：同名文件已存在就跳过（想重截就删掉该文件）
    if (fs.existsSync(file)) {
      log(`  跳过（已存在）${name}`);
      manifest.push({ chapter, slug, file, skipped: true });
      continue;
    }

    try {
      const r = await captureProblem(page, slug, { width: WIDTH });
      await page.screenshot({ path: file, clip: { x: 0, y: 46, width: WIDTH, height: r.h - 46 } });
      log(`  ✓ ${name}（${r.lines} 行代码${r.ac ? '，已解答' : '，未见已解答'}）`);
      manifest.push({ chapter, slug, title: r.title, file, lines: r.lines, ac: r.ac });
    } catch (e) {
      log(`  ✗ ${slug}：${e.message.slice(0, 90)}`);
      manifest.push({ chapter, slug, title: p?.title, file, error: e.message.slice(0, 160) });
    }
    await sleep(350);
  }
  if (LIMIT && done >= LIMIT) break;
}

fs.writeFileSync(path.join(OUT, 'manifest.json'), JSON.stringify(manifest, null, 2), 'utf8');
const ok = manifest.filter(m => !m.error).length;
log(`完成 ${ok}/${manifest.length}，输出目录：${OUT}`);

await ctx.close();
