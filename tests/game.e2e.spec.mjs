import { test, expect } from '@playwright/test';

async function openGame(page, viewport) {
  await page.setViewportSize(viewport);
  const pageErrors = [];
  const consoleErrors = [];
  page.on('pageerror', error => pageErrors.push(error.message));
  page.on('console', message => {
    if (message.type() === 'error') consoleErrors.push(message.text());
  });
  await page.goto('/');
  await expect(page.locator('canvas')).toBeVisible({ timeout: 20000 });
  await expect(page.locator('#brand')).toContainText('WASTELAND');
  await expect(page.locator('#objective')).toContainText('OUTPOST OBJECTIVE');
  await page.waitForTimeout(1200);
  expect(pageErrors, 'uncaught browser exceptions').toEqual([]);
  expect(consoleErrors, 'browser console errors').toEqual([]);
  return { pageErrors, consoleErrors };
}

test('desktop browser starts the 3D scene without runtime errors', async ({ page }) => {
  await openGame(page, { width: 1280, height: 800 });
  const canvas = page.locator('canvas');
  await expect(canvas).toHaveJSProperty('width', 1280);
  await expect(page.locator('#health')).toHaveText('100');
});

test('mobile-sized browser starts and shows touch controls', async ({ page }) => {
  await openGame(page, { width: 390, height: 844 });
  await expect(page.locator('#stick')).toBeVisible();
  await expect(page.locator('#collect')).toBeVisible();
  await expect(page.locator('#attack')).toBeVisible();
  await expect(page.locator('#bag')).toBeVisible();
  await expect(page.locator('#pause')).toBeVisible();
});

test('pause, resume and survivor pack interactions work', async ({ page }) => {
  await openGame(page, { width: 390, height: 844 });
  await page.locator('#pause').click();
  await expect(page.locator('#dialogTitle')).toHaveText('PAUSED');
  await page.getByRole('button', { name: 'RESUME' }).click();
  await expect(page.locator('#overlay')).toBeHidden();
  await page.locator('#bag').click();
  await expect(page.locator('#dialogTitle')).toHaveText('SURVIVOR PACK');
  await expect(page.getByRole('button', { name: /CLOSE/ })).toBeVisible();
  await page.getByRole('button', { name: /CLOSE/ }).click();
  await expect(page.locator('#overlay')).toBeHidden();
});


test('weapon swap updates the equipped weapon and ammunition HUD', async ({ page }) => {
  await openGame(page, { width: 1280, height: 800 });
  await expect(page.locator('#weaponName')).toHaveText('RUSTY MACHETE');
  await expect(page.locator('#ammo')).toHaveText('12/48');
  await page.locator('#weapon').click();
  await expect(page.locator('#weaponName')).toHaveText('PIPE RIFLE');
  await page.locator('#weapon').click();
  await expect(page.locator('#weaponName')).toHaveText('RUSTY MACHETE');
});


test('record a short gameplay walkthrough with weapon switching and attacks', async ({ page }) => {
  await openGame(page, { width: 1280, height: 800 });
  await page.locator('#weapon').click();
  await page.waitForTimeout(500);
  await page.locator('#attack').click();
  await page.waitForTimeout(900);
  await page.locator('#weapon').click();
  await page.waitForTimeout(400);
  await page.locator('#attack').click();
  await page.waitForTimeout(1200);
});


test('pipe rifle can fire and reload its magazine', async ({ page }) => {
  await openGame(page, { width: 1280, height: 800 });
  await page.locator('#weapon').click();
  await page.locator('#attack').click();
  await page.keyboard.press('r');
  await expect(page.locator('#message')).toContainText('RELOADING PIPE RIFLE');
  await page.waitForTimeout(1400);
  await expect(page.locator('#ammo')).toHaveText('12/47');
});


test('keyboard movement is saved and restored after a browser reload', async ({ page }) => {
  await openGame(page, { width: 1280, height: 800 });
  await page.keyboard.down('w');
  await page.waitForTimeout(900);
  await page.keyboard.up('w');
  await page.locator('#pause').click();
  const saved = await page.evaluate(() => JSON.parse(localStorage.getItem('wasteland_save_v1')));
  expect(saved).not.toBeNull();
  expect(Math.hypot(saved.player.x, saved.player.z)).toBeGreaterThan(0.5);
  await page.reload();
  await expect(page.locator('#message')).toContainText('SURVIVOR DATA RESTORED');
  const restored = await page.evaluate(() => JSON.parse(localStorage.getItem('wasteland_save_v1')));
  expect(restored.player.x).toBeCloseTo(saved.player.x, 1);
  expect(restored.player.z).toBeCloseTo(saved.player.z, 1);
  expect(page.locator('#overlay')).toBeHidden();
});
