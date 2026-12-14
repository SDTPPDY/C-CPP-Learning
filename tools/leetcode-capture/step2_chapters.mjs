// 第二步：把题目按数据结构章节归类 → data/chapters.json
// 归类规则：按算法标签加权打分，分高的章节胜出；个别题可用 OVERRIDE 手工钉死。
import fs from 'node:fs';
import { DATA, CHAPTERS, log } from './lc_core.mjs';

const data = JSON.parse(fs.readFileSync(DATA, 'utf8'));

// 章节名 -> { 标签: 权重 }。权重越大越"专有"，通用标签给低分。
export const WEIGHTS = {
  '线性表': { array: 2, 'linked-list': 4, 'two-pointers': 2, 'prefix-sum': 1, matrix: 1, simulation: 0.5 },
  '栈和队列': { stack: 4, queue: 4, 'monotonic-stack': 5, design: 1, 'heap-priority-queue': 1 },
  '串': { string: 2, 'string-matching': 5, 'knuth-morris-pratt-algorithm': 6, 'z-algorithm': 6, 'boyer-moore-string-search-algorithm': 6, 'rolling-hash': 4 },
  '树与二叉树': { tree: 4, 'binary-tree': 4, 'binary-search-tree': 5, trie: 5, 'cartesian-tree': 6, recursion: 1.5, 'divide-and-conquer': 1 },
  '图': { graph: 6, 'union-find': 6, 'shortest-path': 6, dijkstra: 6, 'topological-sort': 6, 'minimum-spanning-tree': 6 },
  '查找': { 'binary-search': 5, 'hash-table': 3, 'data-stream': 1 },
  '排序': { sorting: 5, counting: 2, 'merge-sort': 6, 'quickselect': 6, 'radix-sort': 6, 'bucket-sort': 6 }
};

// 平分时按这个顺序取靠前的章节
const ORDER = ['图', '树与二叉树', '栈和队列', '串', '排序', '查找', '线性表'];

// 需要人工纠正的题：slug -> 章节
export const OVERRIDE = {
  // 'two-sum': '查找',
};

function decide(p) {
  if (OVERRIDE[p.slug]) return [OVERRIDE[p.slug], 99];
  const score = {};
  for (const t of p.tags || []) {
    for (const [ch, m] of Object.entries(WEIGHTS)) {
      if (m[t]) score[ch] = (score[ch] || 0) + m[t];
    }
  }
  const entries = Object.entries(score);
  if (!entries.length) return ['其他', 0];
  entries.sort((a, b) => b[1] - a[1] || ORDER.indexOf(a[0]) - ORDER.indexOf(b[0]));
  return [entries[0][0], entries[0][1]];
}

const chapters = {};
for (const p of data.problems) {
  const [ch] = decide(p);
  (chapters[ch] ||= []).push(p.slug);
}

// 章节内按首次通过时间排序
const order = new Map(data.problems.map(p => [p.slug, p.solvedAt || '9999']));
for (const ch of Object.keys(chapters)) {
  chapters[ch].sort((a, b) => order.get(a).localeCompare(order.get(b)));
}

fs.writeFileSync(CHAPTERS, JSON.stringify(chapters, null, 2), 'utf8');

log('== 章节分布 ==');
for (const [ch, list] of Object.entries(chapters)) log(`  ${ch}: ${list.length}`);
log('写出 data/chapters.json（想改归类就改 WEIGHTS / OVERRIDE 后重新执行本步）');
