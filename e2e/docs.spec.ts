import { existsSync } from 'node:fs';
import AxeBuilder from '@axe-core/playwright';
import { expect, test } from '@playwright/test';

// The docs are only there after `npm run docs`, which CI's build runs
test.skip(!existsSync('dist/api/index.html'), 'The API docs were not generated');

test.beforeEach(async ({ context }) => {
  await context.route(
    (url) => url.hostname !== '127.0.0.1',
    (route) => route.abort()
  );
});

const pages = ['api/', 'api/annotated.html', 'api/classGraphicElement.html'];

test('need nothing from other websites', async ({ page }) => {
  const outside: string[] = [];
  const errors: string[] = [];
  page.on('request', (request) => {
    const { protocol, hostname } = new URL(request.url());
    if (protocol.startsWith('http') && hostname !== '127.0.0.1') outside.push(hostname);
  });
  page.on('pageerror', (error) => errors.push(error.message));
  for (const path of pages) {
    await page.goto(path);
    await page.evaluate(() => document.fonts.ready);
    expect(await page.evaluate(() => document.fonts.check('16px Moderustic'))).toBe(true);
  }
  expect(outside).toEqual([]);
  expect(errors).toEqual([]);
});

test('landing page links to the main classes', async ({ page }) => {
  await page.goto('api/');
  await page
    .locator('.contents')
    .getByRole('link', { name: 'GraphicElement', exact: true })
    .click();
  await expect(page).toHaveTitle(/GraphicElement/);
});

test('fit a phone, with every link in the menu', async ({ page }) => {
  await page.setViewportSize({ width: 320, height: 700 });
  for (const path of pages) {
    await page.goto(path);
    const extra = await page.evaluate(() => document.documentElement.scrollWidth - innerWidth);
    expect(extra, path).toBeLessThanOrEqual(0);
  }
  const menu = page.locator('.header-menu');
  await menu.locator('summary').focus();
  await page.keyboard.press('Enter');
  for (const name of ['Home', 'About', 'Download', 'Try out', 'API Docs', 'GitHub']) {
    await expect(menu.getByRole('link', { name, exact: true })).toBeInViewport();
  }
  await menu.getByRole('link', { name: 'About' }).click();
  await expect(page).toHaveURL(/\/wiRedPanda\/about\/$/);
});

test.describe('theme', () => {
  const docsAreDark = /dark-mode/;
  const siteIsDark = /(^|\s)dark(\s|$)/;

  for (const [system, saved] of [
    ['dark', 'light'],
    ['light', 'dark'],
  ] as const) {
    test(`follows the site's ${saved} mode on a ${system} system`, async ({ page }) => {
      await page.emulateMedia({ colorScheme: system });
      await page.addInitScript((theme) => {
        localStorage.setItem('theme', theme);
      }, saved);
      await page.goto('api/');
      await expect(page.locator('html')).toHaveClass(`${saved}-mode`);
    });
  }

  test('follows the system while nothing is chosen', async ({ page }) => {
    await page.emulateMedia({ colorScheme: 'dark' });
    await page.goto('api/');
    await expect(page.locator('html')).toHaveClass(docsAreDark);
    await page.emulateMedia({ colorScheme: 'light' });
    await expect(page.locator('html')).toHaveClass('light-mode');
  });

  test('changes everywhere from either toggle', async ({ context, page }) => {
    await page.emulateMedia({ colorScheme: 'light' });
    await page.goto('about/');
    const docs = await context.newPage();
    await docs.emulateMedia({ colorScheme: 'light' });
    await docs.goto('api/');

    await docs.getByRole('button', { name: 'Dark mode' }).click();
    await expect(docs.locator('html')).toHaveClass(docsAreDark);
    await expect(page.locator('html')).toHaveClass(siteIsDark);

    await page.locator('theme-toggle button:visible').click();
    await expect(page.locator('html')).not.toHaveClass(siteIsDark);
    await expect(docs.locator('html')).toHaveClass('light-mode');
  });
});

for (const colorScheme of ['light', 'dark'] as const) {
  test(`header and landing page are accessible in ${colorScheme} mode`, async ({
    page,
    browserName,
  }) => {
    test.skip(browserName !== 'chromium', 'One browser is enough for the rules');
    await page.emulateMedia({ colorScheme });
    await page.goto('api/');
    // The rest of the page is Doxygen's own
    const { violations } = await new AxeBuilder({ page })
      .include('#site-header-bar')
      .include('.contents')
      .analyze();
    const problems = violations.flatMap(({ id, nodes }) =>
      nodes.map((node) => `${id}: ${node.html}`)
    );
    expect(problems).toEqual([]);

    await page.goto('api/classGraphicElement.html');
    const contrast = await new AxeBuilder({ page }).withRules(['color-contrast']).analyze();
    expect(contrast.violations).toEqual([]);
  });
}
