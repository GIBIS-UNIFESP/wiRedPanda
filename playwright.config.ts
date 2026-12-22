import { defineConfig, devices } from '@playwright/test';

// Runs against the real build (`npm run build` first), under the same base path as the live site.
const url = 'http://127.0.0.1:4329/wiRedPanda/';

export default defineConfig({
  testDir: 'e2e',
  fullyParallel: true,
  forbidOnly: !!process.env['CI'],
  retries: process.env['CI'] ? 1 : 0,
  reporter: 'list',
  use: { baseURL: url, locale: 'en-US' },
  projects: [
    {
      name: 'chromium',
      use: {
        ...devices['Desktop Chrome'],
        // The back/forward cache needs the full browser instead of the headless shell,
        // and Playwright turns it off by default
        channel: 'chromium',
        launchOptions: { ignoreDefaultArgs: ['--disable-back-forward-cache'] },
      },
    },
    { name: 'firefox', use: devices['Desktop Firefox'] },
    { name: 'webkit', use: devices['Desktop Safari'] },
  ],
  webServer: {
    command: 'npx astro preview --host 127.0.0.1 --port 4329',
    url,
    reuseExistingServer: !process.env['CI'],
  },
});
