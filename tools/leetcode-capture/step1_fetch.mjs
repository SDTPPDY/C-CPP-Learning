// 第一步：登录 + 抓「已通过题目」和「提交历史」→ data/data.json
import fs from 'node:fs';
import { open, ensureLogin, gql, log, sleep, DATA, DIR } from './lc_core.mjs';

const { ctx, page } = await open();
const me = await ensureLogin(page, ctx);

// A. 已通过题目（含难度、算法标签）。力扣中国站字段：problemsetQuestionList
const QLIST = `query ql($limit: Int, $skip: Int, $filters: QuestionListFilterInput) {
  problemsetQuestionList(limit: $limit, skip: $skip, filters: $filters) {
    total
    questions { title titleSlug difficulty status topicTags { slug name } }
  }
}`;

let solved = [], skip = 0, total = null;
while (true) {
  const d = await gql(page, QLIST, { limit: 100, skip, filters: { status: 'AC' } });
  const node = d?.problemsetQuestionList;
  if (!node) { log('已通过列表拉取中断，skip =', skip); break; }
  total = node.total;
  const qs = node.questions || [];
  solved.push(...qs);
  log(`已通过 ${solved.length}/${total}`);
  if (solved.length >= total || qs.length === 0) break;
  skip += qs.length;
  await sleep(900);
}

// B. 提交历史（用来补"提交时间/语言/尝试次数"）
const SLIST = `query sl($offset: Int!, $limit: Int!, $lastKey: String) {
  submissionList(offset: $offset, limit: $limit, lastKey: $lastKey) {
    hasNext lastKey
    submissions { id title statusDisplay lang timestamp }
  }
}`;

let subs = [], offset = 0, lastKey = null, complete = true;
for (let p = 0; p < 150; p++) {
  const d = await gql(page, SLIST, { offset, limit: 20, lastKey });
  if (!d?.submissionList) { complete = false; log('提交历史中断 offset =', offset); break; }
  const list = d.submissionList.submissions || [];
  subs.push(...list);
  if (!d.submissionList.hasNext || list.length === 0) break;
  offset += list.length;
  lastKey = d.submissionList.lastKey || null;
  if (p % 5 === 0) log(`提交 ${subs.length} 条…`);
  await sleep(800);
}
log(`提交历史 ${subs.length} 条（完整=${complete}）`);

const subByTitle = new Map();
for (const s of subs) {
  let r = subByTitle.get(s.title);
  if (!r) { r = { tries: 0, acs: 0, langs: new Set(), firstAC: null }; subByTitle.set(s.title, r); }
  r.tries++;
  r.langs.add(s.lang);
  if (/Accepted|通过/.test(s.statusDisplay || '')) {
    r.acs++;
    if (!r.firstAC || s.timestamp < r.firstAC) r.firstAC = s.timestamp;
  }
}

const problems = solved.map(q => {
  const h = subByTitle.get(q.title);
  return {
    slug: q.titleSlug,
    title: q.title,
    difficulty: q.difficulty,
    tags: (q.topicTags || []).map(t => t.slug),
    attempts: h ? h.tries : 0,
    solvedAt: h?.firstAC ? new Date(h.firstAC * 1000).toISOString().slice(0, 10) : null,
    lang: h ? [...h.langs].join(',') : null
  };
}).sort((a, b) => (a.solvedAt || '9999').localeCompare(b.solvedAt || '9999'));

fs.mkdirSync(DIR, { recursive: true });
fs.writeFileSync(DATA, JSON.stringify({
  site: 'https://leetcode.cn',
  fetchedAt: new Date().toISOString(),
  user: me,
  totalSolved: problems.length,
  submissions: subs.length,
  historyComplete: complete,
  problems
}, null, 2), 'utf8');

const dist = {};
for (const p of problems) dist[p.difficulty] = (dist[p.difficulty] || 0) + 1;
log(`写出 data/data.json：通过 ${problems.length} 题`, JSON.stringify(dist));

await ctx.close();
process.exit(0);
