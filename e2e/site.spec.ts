import AxeBuilder from '@axe-core/playwright';
import { expect, test as base, type Locator, type Page } from '@playwright/test';
import { getAllLocales, defaultLocale } from '../src/i18n/locales';

interface Sent {
  website: string;
  event: string;
  data?: Record<string, unknown>;
}

// Stands in for Umami's script, which also installs itself only once and reads the id from its tag
const FAKE_TRACKER = `if (!window.umami) {
  const website = document.currentScript.dataset.websiteId;
  window.umami = { track: (event, data) => fetch('https://cloud.umami.is/api/send', {
    method: 'POST', mode: 'no-cors', body: JSON.stringify({ website, event, data }) }) };
}`;

// Every test answers Umami's requests itself, so none reach the real dashboards
const test = base.extend<{ sent: Sent[] }>({
  sent: [
    async ({ context }, use) => {
      const sent: Sent[] = [];
      await context.route('https://cloud.umami.is/**', async (route) => {
        if (route.request().method() === 'POST') {
          sent.push(JSON.parse(route.request().postData() ?? '{}') as Sent);
          await route.fulfill({ status: 200 });
        } else {
          await route.fulfill({ contentType: 'text/javascript', body: FAKE_TRACKER });
        }
      });
      await use(sent);
    },
    { auto: true },
  ],
});

const banner = (page: Page) => page.locator('locale-banner');
const theme = (page: Page) => page.locator('.theme-switch:visible');
const langButton = (page: Page) => page.locator('.lang-switcher-btn:visible');
const langMenu = (page: Page) => page.locator('.lang-switcher-dropdown:visible');
const isDark = (page: Page) =>
  page.evaluate(() => document.documentElement.classList.contains('dark'));

async function boundingBox(locator: Locator) {
  const box = await locator.boundingBox();
  if (!box) throw new Error('The element is not visible');
  return { left: box.x, right: box.x + box.width, bottom: box.y + box.height };
}

async function setLanguages(page: Page, languages: string[]) {
  await page.context().addInitScript((value) => {
    Object.defineProperty(navigator, 'languages', { get: () => value });
  }, languages);
}

test.describe('language banner', () => {
  test('stays hidden when the page is in the right language', async ({ page }) => {
    await page.goto('about/');
    await expect(theme(page)).toHaveAttribute('aria-checked', 'false');
    await expect(banner(page)).toBeHidden();
  });

  test('offers the first available language without redirecting', async ({ page }) => {
    await setLanguages(page, ['ca', 'es-ES', 'de']);
    await page.goto('about/?utm=x#team');
    await expect(banner(page).getByRole('link')).toHaveText('Ver esta página en español');
    await expect(banner(page)).toHaveAttribute('lang', 'es');
    await expect(page).toHaveURL(/wiRedPanda\/about\/\?utm=x#team$/);
  });

  test('keeps the query string and hash, and stays away afterwards', async ({ page }) => {
    await setLanguages(page, ['pt-BR']);
    await page.goto('about/?utm=x#team');
    await banner(page).getByRole('link').click();
    await expect(page).toHaveURL(/wiRedPanda\/pt-br\/about\/\?utm=x#team$/);
    await expect(banner(page)).toBeHidden();

    const other = await page.context().newPage();
    await other.goto('about/');
    await expect(theme(other)).toBeVisible();
    await expect(banner(other)).toBeHidden();
  });

  test('is right-to-left for Arabic', async ({ page }) => {
    await setLanguages(page, ['ar']);
    await page.goto('about/');
    await expect(banner(page)).toHaveAttribute('dir', 'rtl');
  });

  test('stays away in new tabs once closed', async ({ page }) => {
    await setLanguages(page, ['de']);
    await page.goto('about/');
    await banner(page).getByRole('button', { name: 'Schließen' }).click();
    await expect(banner(page)).toBeHidden();

    const other = await page.context().newPage();
    await other.goto('download/');
    await expect(theme(other)).toBeVisible();
    await expect(banner(other)).toBeHidden();
  });

  test('choosing English sticks in new tabs', async ({ page }) => {
    await setLanguages(page, ['pt-BR']);
    await page.goto('pt-br/about/?utm=x#team');
    await langButton(page).click();
    await langMenu(page).getByRole('link', { name: 'English' }).click();
    await expect(page).toHaveURL(/wiRedPanda\/about\/\?utm=x#team$/);

    const other = await page.context().newPage();
    await other.goto('');
    await expect(other).toHaveURL(/wiRedPanda\/$/);
    await expect(banner(other)).toBeHidden();
  });
});

test.describe('controls', () => {
  test('work after leaving the site and pressing Back', async ({
    browser,
    browserName,
    baseURL,
  }) => {
    // Request routing turns off the back/forward cache, so analytics are turned off instead
    const context = await browser.newContext({ baseURL: baseURL ?? '' });
    await context.addInitScript(() => {
      Object.defineProperty(navigator, 'doNotTrack', { get: () => '1' });
    });
    const page = await context.newPage();
    await page.goto('about/');
    await page.evaluate(() => (document.title = 'left'));
    // Not the web app, whose page reloads itself and can do so while Back is pressed
    await page.goto('latest-release.json');
    await page.goBack({ waitUntil: 'commit' });
    // Only Chromium keeps the page in memory here, which is what used to break the controls
    if (browserName === 'chromium') await expect(page).toHaveTitle('left');
    await theme(page).click();
    expect(await isDark(page)).toBe(true);
    await langButton(page).click();
    await expect(langMenu(page)).toBeVisible();
    await context.close();
  });

  test('work while the analytics server does not answer', async ({ page }) => {
    await page.route('https://cloud.umami.is/**', () => undefined);
    await page.goto('about/', { waitUntil: 'domcontentloaded' });
    await theme(page).click();
    expect(await isDark(page)).toBe(true);
  });

  test('keep working after moving between pages', async ({ page }) => {
    await page.goto('about/');
    await page.getByRole('link', { name: 'Download', exact: true }).first().click();
    await expect(page).toHaveURL(/download/);
    await theme(page).click();
    expect(await isDark(page)).toBe(true);
    await expect(theme(page)).toHaveAttribute('aria-checked', 'true');
  });

  test('language menu closes with Escape and by leaving it', async ({ page }) => {
    await page.goto('about/');
    await langButton(page).click();
    await langMenu(page).getByRole('link').first().focus();
    await page.keyboard.press('Escape');
    await expect(langMenu(page)).toBeHidden();
    await expect(langButton(page)).toBeFocused();

    await langButton(page).click();
    await page.mouse.click(20, 700); // An empty corner of the page
    await expect(langMenu(page)).toBeHidden();

    await langButton(page).click();
    await theme(page).focus();
    await expect(langMenu(page)).toBeHidden();
  });

  test('mobile menu closes with Escape and when the other menu opens', async ({ page }) => {
    await page.setViewportSize({ width: 390, height: 800 });
    await page.goto('about/');
    const button = page.locator('#mobile-menu-btn');
    const menu = page.locator('#mobile-menu');
    await button.click();
    await expect(menu).toBeVisible();
    await page.keyboard.press('Escape');
    await expect(menu).toBeHidden();
    await expect(button).toBeFocused();

    await button.click();
    await langButton(page).click();
    await expect(menu).toBeHidden();
    await expect(langMenu(page)).toBeVisible();
  });

  test('mobile menu fits a phone in landscape', async ({ page }) => {
    await page.setViewportSize({ width: 667, height: 320 });
    await page.goto('about/');
    await page.locator('#mobile-menu-btn').click();
    const box = await boundingBox(page.locator('#mobile-menu'));
    expect(box.bottom).toBeLessThanOrEqual(320);
    const github = page.locator('#mobile-menu a').last();
    await github.scrollIntoViewIfNeeded();
    await expect(github).toBeInViewport({ ratio: 1 });
  });

  test('language menu fits the window in every language', async ({ page, browserName }) => {
    test.skip(browserName !== 'chromium', 'One browser is enough for the layout');
    test.setTimeout(120_000);
    for (const locale of getAllLocales()) {
      await page.goto(locale === defaultLocale ? 'about/' : `${locale}/about/`);
      for (const width of [320, 360, 390, 768, 1280, 1920]) {
        await page.setViewportSize({ width, height: 700 });
        const where = `${locale} at ${String(width)}px`;
        await langButton(page).click();
        const box = await boundingBox(langMenu(page));
        const visible = await page.evaluate(() => document.documentElement.clientWidth);
        expect(box.left, where).toBeGreaterThanOrEqual(0);
        expect(box.right, where).toBeLessThanOrEqual(visible);
        expect(box.bottom, where).toBeLessThanOrEqual(700);
        await page.keyboard.press('Escape');
      }
    }
  });
});

test.describe('analytics', () => {
  const ids = ['8cf1c01a-4505-4de2-a5ea-0facfe5a71dd', 'fe7ce6ae-37b9-4b74-852f-12535d614ff7'];

  test('a download and a copy each send one event per dashboard', async ({ page, sent }) => {
    await page.context().route('https://github.com/**', (route) => route.abort());
    await page.goto('download/');
    await page.locator('#linux-x64-link').click();
    await page
      .getByRole('button', { name: /^Copy .* install command$/ })
      .first()
      .click();
    await expect.poll(() => sent.length).toBe(4);
    for (const website of ids) {
      expect(sent).toContainEqual({ website, event: 'Download', data: { platform: 'Linux-x64' } });
      expect(sent).toContainEqual({
        website,
        event: 'Copy Install Command',
        data: { platform: 'arch' },
      });
    }
  });

  test('nothing is loaded with Do Not Track', async ({ page }) => {
    await page.addInitScript(() => {
      Object.defineProperty(navigator, 'doNotTrack', { get: () => '1' });
    });
    let requests = 0;
    page.on('request', (request) => {
      if (request.url().includes('umami')) requests++;
    });
    await page.goto('download/', { waitUntil: 'networkidle' });
    expect(requests).toBe(0);
  });
});

test.describe('home page', () => {
  const letters = (page: Page) => page.locator('.hero-letter');

  test('plays the intro once and ends with everything visible', async ({ page }) => {
    await page.goto('');
    await expect(page.locator('html')).toHaveClass(/intro/);
    for (const selector of ['.hero-letter >> nth=4', 'p.hero-after', '#site-header']) {
      await expect(page.locator(selector)).toHaveCSS('opacity', '1', { timeout: 8000 });
    }
    await page.reload();
    await expect(page.locator('html')).not.toHaveClass(/intro/);
  });

  test('is visible when the browser blocks storage', async ({ page }) => {
    await page.addInitScript(() => {
      for (const area of ['localStorage', 'sessionStorage']) {
        Object.defineProperty(window, area, {
          get: () => {
            throw new DOMException('Blocked', 'SecurityError');
          },
        });
      }
    });
    const errors: Error[] = [];
    page.on('pageerror', (error) => errors.push(error));
    await page.emulateMedia({ colorScheme: 'dark' });
    await page.goto('');
    await expect(letters(page).first()).toHaveCSS('opacity', '1');
    expect(await isDark(page)).toBe(true);
    await theme(page).click();
    expect(await isDark(page)).toBe(false);
    expect(errors).toEqual([]);
  });

  test('downloads and plays the video only when it scrolls into view', async ({
    page,
    browserName,
  }) => {
    // Not every test browser can play or report the video, so count the attempts
    let plays = 0;
    await page.exposeFunction('countPlay', () => plays++);
    await page.addInitScript(() => {
      HTMLMediaElement.prototype.play = () =>
        (window as unknown as { countPlay: () => Promise<void> }).countPlay();
    });
    const videos: string[] = [];
    page.on('request', (request) => {
      if (request.url().endsWith('.mp4')) videos.push(request.url());
    });
    await page.goto('', { waitUntil: 'networkidle' });
    expect(plays).toBe(0);
    await expect(page.locator('video')).toHaveAttribute('preload', 'none');
    // That is only a hint, which WebKit ignores on Linux
    if (browserName !== 'webkit') expect(videos).toEqual([]);
    await page.locator('video').scrollIntoViewIfNeeded();
    await expect.poll(() => plays).toBe(1);
  });

  test.describe('without JavaScript', () => {
    test.use({ javaScriptEnabled: false });
    test('shows the title and no banner', async ({ page }) => {
      await page.goto('');
      await expect(letters(page).first()).toHaveCSS('opacity', '1');
      await expect(page.locator('p.hero-after')).toHaveCSS('opacity', '1');
      await expect(banner(page)).toBeHidden();
    });
  });
});

test.describe('404 page', () => {
  test('uses the language of the address and links only to pages that exist', async ({ page }) => {
    await page.goto('de/missing/');
    await expect(page.locator('not-found-text')).toHaveAttribute('lang', 'de');
    await expect(page.locator('#err-back')).toHaveAttribute('href', '/wiRedPanda/de/');
    await expect(page.locator('meta[name=robots]')).toHaveAttribute('content', 'noindex');
    await expect(page.locator('link[rel=canonical], link[hreflang]')).toHaveCount(0);
    await expect(banner(page)).toHaveCount(0);
    await langButton(page).click();
    await expect(langMenu(page).getByRole('link', { name: 'Français' })).toHaveAttribute(
      'href',
      '/wiRedPanda/fr/'
    );
  });

  test("falls back to the visitor's language", async ({ page }) => {
    await setLanguages(page, ['ca', 'es']);
    await page.goto('missing/');
    await expect(page.locator('not-found-text')).toHaveAttribute('lang', 'es');
  });
});

test.describe('every page', () => {
  test('uses only its own files and links without redirects', async ({ page, request }) => {
    const outside = new Set<string>();
    page.on('request', (sent) => {
      const { protocol, hostname } = new URL(sent.url());
      const isExpected = ['127.0.0.1', 'cloud.umami.is'].includes(hostname);
      if (protocol.startsWith('http') && !isExpected) outside.add(hostname);
    });
    const links = new Set<string>();
    for (const path of [
      '',
      'about/',
      'download/',
      'de/',
      'de/about/',
      'de/download/',
      'missing/',
    ]) {
      await page.goto(path);
      const found = await page
        .locator('a[href^="/"]')
        .evaluateAll((anchors) => anchors.map((a) => (a as HTMLAnchorElement).pathname));
      found.forEach((link) => links.add(link));
    }
    expect([...outside]).toEqual([]);
    for (const link of links) {
      if (link.includes('/api/')) continue; // Only there after `npm run docs`
      const response = await request.head(link, { maxRedirects: 0 });
      expect(response.status(), link).toBe(200);
    }
  });

  test('uses the bundled font', async ({ page }) => {
    await page.goto('about/');
    const loaded = await page.evaluate(async () => {
      await document.fonts.ready;
      return [...document.fonts].filter((font) => font.status === 'loaded').length;
    });
    expect(loaded).toBeGreaterThan(0);
  });

  for (const colorScheme of ['light', 'dark'] as const) {
    test(`has no accessibility problems in ${colorScheme} mode`, async ({ page, browserName }) => {
      test.skip(browserName !== 'chromium', 'One browser is enough for the rules');
      await page.emulateMedia({ colorScheme, reducedMotion: 'reduce' });
      for (const path of ['', 'about/', 'download/', 'missing/']) {
        await page.goto(path);
        const { violations } = await new AxeBuilder({ page }).analyze();
        const problems = violations.flatMap(({ id, nodes }) =>
          nodes.map((node) => `${id}: ${node.html}`)
        );
        expect(problems, path).toEqual([]);
      }
    });
  }

  for (const path of ['', 'about/', 'download/']) {
    test(`/${path} fits narrow screens in every language`, async ({ page, browserName }) => {
      test.skip(browserName !== 'chromium', 'One browser is enough for the layout');
      test.setTimeout(120_000);
      await page.emulateMedia({ reducedMotion: 'reduce' });
      for (const locale of getAllLocales()) {
        await page.goto(locale === defaultLocale ? path : `${locale}/${path}`);
        for (const width of [320, 390, 768, 1280]) {
          await page.setViewportSize({ width, height: 700 });
          const extra = await page.evaluate(
            () => document.documentElement.scrollWidth - document.documentElement.clientWidth
          );
          const where = `${locale} at ${String(width)}px`;
          expect(extra, where).toBeLessThanOrEqual(0);
          const name = await page.locator('site-header a').first().boundingBox();
          const flag = await langButton(page).boundingBox();
          const overlap =
            name && flag && name.x < flag.x + flag.width && flag.x < name.x + name.width;
          expect(overlap, `the logo and the language menu overlap, ${where}`).toBe(false);
        }
      }
    });
  }
});
