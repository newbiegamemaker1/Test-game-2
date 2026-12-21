import test from 'node:test';
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { spawnSync } from 'node:child_process';

const html = await readFile(new URL('../index.html', import.meta.url), 'utf8');
const moduleScript = html.match(/<script type="module">([\\s\\S]*?)<\\/script>/);

test('game page contains the expected mobile and HUD entry points', () => {
  assert.match(html, /id="stick"/);
  assert.match(html, /id="collect"/);
  assert.match(html, /id="attack"/);
  assert.match(html, /id="overlay"/);
  assert.match(html, /id="bag"/);
  assert.match(html, /id="pause"/);
});

test('game module parses as JavaScript without executing browser code', () => {
  assert.ok(moduleScript, 'module script exists');
  const check = spawnSync(process.execPath, ['--check', '--input-type=module'], {
    input: moduleScript[1],
    encoding: 'utf8'
  });
  assert.equal(check.status, 0, check.stderr || check.stdout);
});

test('keyboard and touch movement paths are both present', () => {
  assert.match(html, /keys\\.KeyD/);
  assert.match(html, /keys\\.ArrowRight/);
  assert.match(html, /inputX/);
  assert.match(html, /pointermove/);
});

test('survival pack supports consumables and a scrap medkit recipe', () => {
  assert.match(html, /waterItems/);
  assert.match(html, /food/);
  assert.match(html, /CRAFT MEDKIT/);
  assert.match(html, /scrap>=3/);
});

test('dead runs cannot be autosaved or restored as a live survivor', () => {
  assert.match(html, /if\\(dead\\)return false/);
  assert.match(html, /if\\(!dead\\)saveGame\\(true\\)/);
  assert.match(html, /Number\\(d\\.health\\)<=0/);
  assert.match(html, /localStorage\\.removeItem\\(SAVE_KEY\\)/);
});

test('pause, resume and restart controls are wired', () => {
  assert.match(html, /function pauseGame\\(/);
  assert.match(html, /function restartRun\\(/);
  assert.match(html, /Escape/);
});
