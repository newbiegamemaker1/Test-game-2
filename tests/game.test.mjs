import test from 'node:test';
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { spawnSync } from 'node:child_process';

const html = await readFile(new URL('../index.html', import.meta.url), 'utf8');
const moduleStart = html.indexOf('<script type="module">');
const moduleEnd = html.indexOf('</script>', moduleStart);
const moduleScript = moduleStart >= 0 && moduleEnd > moduleStart
  ? html.slice(moduleStart + '<script type="module">'.length, moduleEnd)
  : '';

test('game page contains the expected mobile and HUD entry points', () => {
  for (const id of ['stick', 'collect', 'attack', 'overlay', 'bag', 'pause']) {
    assert.ok(html.includes('id="' + id + '"'), 'missing element: ' + id);
  }
});


test('every statically referenced DOM id exists in the page', () => {
  const referenced = [...moduleScript.matchAll(/\$\('([A-Za-z][A-Za-z0-9_-]*)'\)/g)]
    .map(match => match[1]);
  const missing = [...new Set(referenced)].filter(id => !html.includes('id="' + id + '"'));
  assert.deepEqual(missing, [], 'missing DOM elements referenced by the game: ' + missing.join(', '));
});

test('game module parses as JavaScript without executing browser code', () => {
  assert.ok(moduleScript, 'module script exists');
  const check = spawnSync(process.execPath, ['--check', '--input-type=module'], {
    input: moduleScript,
    encoding: 'utf8'
  });
  assert.equal(check.status, 0, check.stderr || check.stdout);
});

test('keyboard and touch movement paths are both present', () => {
  for (const token of ['keys.KeyD', 'keys.ArrowRight', 'inputX', 'pointermove']) {
    assert.ok(html.includes(token), 'missing movement path: ' + token);
  }
});

test('survival pack supports consumables and a scrap medkit recipe', () => {
  for (const token of ['waterItems', 'food', 'CRAFT MEDKIT', 'scrap>=3']) {
    assert.ok(html.includes(token), 'missing inventory feature: ' + token);
  }
});

test('dead runs cannot be autosaved or restored as a live survivor', () => {
  for (const token of ['if(dead)return false', 'if(!dead)saveGame(true)', 'Number(d.health)<=0', 'localStorage.removeItem(SAVE_KEY)']) {
    assert.ok(html.includes(token), 'missing save-safety guard: ' + token);
  }
});

test('pause, resume and restart controls are wired', () => {
  for (const token of ['function pauseGame(', 'function restartRun(){dead=true;paused=false;localStorage.removeItem(SAVE_KEY)', 'Escape']) {
    assert.ok(html.includes(token), 'missing pause feature: ' + token);
  }
});

test('outpost mission tracks objectives and awards its completion reward once', () => {
  for (const token of ['Caches 0/3', 'supplies>=3&&kills>=2', 'OUTPOST SECURED', 'scrap+=10', 'missionComplete']) {
    assert.ok(html.includes(token), 'missing mission logic: ' + token);
  }
});
