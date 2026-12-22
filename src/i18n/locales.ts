// The languages of the site and their addresses. Kept apart from the translated
// texts in index.ts, so scripts that run in the browser can import this file
// without downloading all of them.

export const languages = {
  en: 'English',
  'pt-br': 'Português (BR)',
  es: 'Español',
  zh: '中文 (简体)',
  ja: '日本語',
  fr: 'Français',
  de: 'Deutsch',
  ar: 'العربية',
  bg: 'Български',
  bn: 'বাংলা',
  cs: 'Čeština',
  da: 'Dansk',
  el: 'Ελληνικά',
  et: 'Eesti',
  fa: 'فارسی',
  fi: 'Suomi',
  he: 'עברית',
  hi: 'हिंदी',
  hr: 'Hrvatski',
  hu: 'Magyar',
  id: 'Bahasa Indonesia',
  it: 'Italiano',
  ko: '한국어',
  lt: 'Lietuvių',
  lv: 'Latviešu',
  ms: 'Bahasa Melayu',
  nb: 'Norsk',
  nl: 'Nederlands',
  pl: 'Polski',
  pt: 'Português (PT)',
  ro: 'Română',
  ru: 'Русский',
  sk: 'Slovenčina',
  sv: 'Svenska',
  th: 'ภาษาไทย',
  tr: 'Türkçe',
  uk: 'Українська',
  vi: 'Tiếng Việt',
  'zh-hant': '中文 (繁體)',
} as const;

export const defaultLocale = 'en' as const;

export type Locale = keyof typeof languages;
export const localeFlags: Record<Locale, string> = {
  en: 'circle-flags:us',
  'pt-br': 'circle-flags:br',
  es: 'circle-flags:es',
  zh: 'circle-flags:cn',
  ja: 'circle-flags:jp',
  fr: 'circle-flags:fr',
  de: 'circle-flags:de',
  ar: 'circle-flags:sa',
  bg: 'circle-flags:bg',
  bn: 'circle-flags:bd',
  cs: 'circle-flags:cz',
  da: 'circle-flags:dk',
  el: 'circle-flags:gr',
  et: 'circle-flags:ee',
  fa: 'circle-flags:ir',
  fi: 'circle-flags:fi',
  he: 'circle-flags:il',
  hi: 'circle-flags:in',
  hr: 'circle-flags:hr',
  hu: 'circle-flags:hu',
  id: 'circle-flags:id',
  it: 'circle-flags:it',
  ko: 'circle-flags:kr',
  lt: 'circle-flags:lt',
  lv: 'circle-flags:lv',
  ms: 'circle-flags:my',
  nb: 'circle-flags:no',
  nl: 'circle-flags:nl',
  pl: 'circle-flags:pl',
  pt: 'circle-flags:pt',
  ro: 'circle-flags:ro',
  ru: 'circle-flags:ru',
  sk: 'circle-flags:sk',
  sv: 'circle-flags:se',
  th: 'circle-flags:th',
  tr: 'circle-flags:tr',
  uk: 'circle-flags:ua',
  vi: 'circle-flags:vn',
  'zh-hant': 'circle-flags:tw',
};

const rtlLocales = new Set<Locale>(['ar', 'fa', 'he']);

/**
 * Ordered list of [browser language, locale] pairs.
 *
 * Rules:
 * - More specific codes (region/script) must come before shorter ones, so that
 *   e.g. "pt-BR" matches before the generic "pt" entry.
 * - Every locale must appear as a target at least once; the test suite enforces
 *   this, so adding a locale without updating this map fails CI.
 */
export const browserLocaleMap: readonly [string, Locale][] = [
  // ── Region / script codes (specific → generic) ──────────────────────────
  ['pt-br', 'pt-br'], // pt-BR  → Brazilian Portuguese
  ['zh-tw', 'zh-hant'], // zh-TW  → Traditional Chinese
  ['zh-hk', 'zh-hant'], // zh-HK  → Traditional Chinese
  ['zh-mo', 'zh-hant'], // zh-MO  → Traditional Chinese
  ['zh-hant', 'zh-hant'], // zh-Hant, zh-Hant-TW → Traditional Chinese
  ['zh-hans', 'zh'], // zh-Hans, zh-Hans-CN → Simplified Chinese
  ['no', 'nb'], // Norwegian (generic) → Bokmål
  ['nn', 'nb'], // Norwegian Nynorsk → Bokmål, the closest one available
  // ── Generic 2-letter language codes ─────────────────────────────────────
  ['ar', 'ar'],
  ['bg', 'bg'],
  ['bn', 'bn'],
  ['cs', 'cs'],
  ['da', 'da'],
  ['de', 'de'],
  ['el', 'el'],
  ['en', 'en'],
  ['es', 'es'],
  ['et', 'et'],
  ['fa', 'fa'],
  ['fi', 'fi'],
  ['fr', 'fr'],
  ['he', 'he'],
  ['hi', 'hi'],
  ['hr', 'hr'],
  ['hu', 'hu'],
  ['id', 'id'],
  ['it', 'it'],
  ['ja', 'ja'],
  ['ko', 'ko'],
  ['lt', 'lt'],
  ['lv', 'lv'],
  ['ms', 'ms'],
  ['nb', 'nb'],
  ['nl', 'nl'],
  ['pl', 'pl'],
  ['pt', 'pt'], // generic pt / pt-PT → European Portuguese
  ['ro', 'ro'],
  ['ru', 'ru'],
  ['sk', 'sk'],
  ['sv', 'sv'],
  ['th', 'th'],
  ['tr', 'tr'],
  ['uk', 'uk'],
  ['vi', 'vi'],
  ['zh', 'zh'], // generic zh / zh-CN / zh-Hans → Simplified Chinese
];

/**
 * Match one browser language (e.g. "pt-BR") to a locale of this site, or
 * return `null`. Compares whole subtags, so "fil" doesn't match "fi".
 */
export function matchBrowserLanguage(lang: string): Locale | null {
  const l = lang.toLowerCase();
  for (const [prefix, target] of browserLocaleMap) {
    if (l === prefix || l.startsWith(prefix + '-')) return target;
  }
  return null;
}

const basePath = () => import.meta.env.BASE_URL.replace(/\/$/, '');

/** Remove the site's base path, but only as a whole segment. */
function stripBase(path: string): string {
  const base = basePath();
  return path === base || path.startsWith(`${base}/`) ? path.slice(base.length) : path;
}

/** Whether a string (e.g. one read from browser storage) is a locale of this site. */
export function isLocale(value: string | null | undefined): value is Locale {
  return typeof value === 'string' && Object.hasOwn(languages, value);
}

/**
 * Extract the locale from the current URL pathname.
 * With Astro's i18n routing (prefixDefaultLocale: false),
 * English pages have no prefix, other locale pages have /{locale}/ prefix.
 */
export function getLocaleFromUrl(url: URL): Locale {
  // Check if the path starts with a known locale prefix
  const [first] = stripBase(url.pathname).split('/').filter(Boolean);
  return isLocale(first) ? first : defaultLocale;
}

/**
 * Get the localized path for a given path and locale.
 */
export function getLocalePath(path: string, locale: Locale): string {
  const base = basePath();

  // Normalize the path: strip base and any existing locale prefix
  let cleanPath = stripBase(path);
  // Strip locale prefix if present
  for (const loc of Object.keys(languages)) {
    if (loc !== defaultLocale && (cleanPath === `/${loc}` || cleanPath.startsWith(`/${loc}/`))) {
      cleanPath = cleanPath.slice(`/${loc}`.length);
      break;
    }
  }

  // Ensure cleanPath starts with /
  if (!cleanPath.startsWith('/')) {
    cleanPath = '/' + cleanPath;
  }
  // The pages are served with a trailing slash; without it, each visit is redirected
  if (!cleanPath.endsWith('/')) {
    cleanPath += '/';
  }

  // Build the localized path
  if (locale === defaultLocale) {
    return `${base}${cleanPath}`;
  }
  return `${base}/${locale}${cleanPath}`;
}

/**
 * Get the HTML lang attribute value for a locale.
 * Most locale keys map directly to a BCP 47 tag; only three need remapping.
 */
export function getHtmlLang(locale: Locale): string {
  const overrides: Partial<Record<Locale, string>> = {
    'pt-br': 'pt-BR',
    zh: 'zh-CN',
    'zh-hant': 'zh-TW',
  };
  return overrides[locale] ?? locale;
}

/**
 * Get the text direction for a locale ('ltr' or 'rtl').
 */
export function getLocaleDir(locale: Locale): 'ltr' | 'rtl' {
  return rtlLocales.has(locale) ? 'rtl' : 'ltr';
}

/**
 * Get all other locales (for language switcher and hreflang generation).
 */
export function getOtherLocales(locale: Locale): Locale[] {
  return (Object.keys(languages) as Locale[]).filter((l) => l !== locale);
}

/**
 * Get ALL locales.
 */
export function getAllLocales(): Locale[] {
  return Object.keys(languages) as Locale[];
}

/**
 * Generate static paths for [...locale] dynamic routes.
 * Returns an array suitable for Astro's getStaticPaths().
 * The default locale maps to `undefined` (no prefix), others to their locale key.
 */
export function getStaticLocalePaths() {
  return getAllLocales().map((locale) => ({
    params: { locale: locale === defaultLocale ? undefined : locale },
    props: { locale },
  }));
}
