import { icons } from '@iconify-json/circle-flags';
import { afterEach, beforeEach, describe, it, expect, vi } from 'vitest';
import {
  getLocaleFromUrl,
  getLocalePath,
  getHtmlLang,
  getLocaleDir,
  useTranslations,
  getOtherLocales,
  getAllLocales,
  getStaticLocalePaths,
  matchBrowserLanguage,
  browserLocaleMap,
  isLocale,
  defaultLocale,
  languages,
  localeFlags,
  type Locale,
} from './index';

const url = (path: string) => new URL(`https://x.com${path}`);

// ---------------------------------------------------------------------------

describe('getLocaleFromUrl', () => {
  it('returns default locale for root', () => {
    expect(getLocaleFromUrl(url('/'))).toBe('en');
  });

  it('returns default locale for English path (no prefix)', () => {
    expect(getLocaleFromUrl(url('/about'))).toBe('en');
  });

  it('detects pt-br at root', () => {
    expect(getLocaleFromUrl(url('/pt-br/'))).toBe('pt-br');
  });

  it('detects pt-br on nested path', () => {
    expect(getLocaleFromUrl(url('/pt-br/about'))).toBe('pt-br');
  });

  it('detects es', () => {
    expect(getLocaleFromUrl(url('/es/'))).toBe('es');
  });

  it('detects zh on nested path', () => {
    expect(getLocaleFromUrl(url('/zh/download'))).toBe('zh');
  });

  it('detects ja', () => {
    expect(getLocaleFromUrl(url('/ja/'))).toBe('ja');
  });

  it('detects fr', () => {
    expect(getLocaleFromUrl(url('/fr/about'))).toBe('fr');
  });

  it('detects de', () => {
    expect(getLocaleFromUrl(url('/de/'))).toBe('de');
  });

  it('does not treat /en/ as a locale prefix (default has no prefix)', () => {
    expect(getLocaleFromUrl(url('/en/'))).toBe('en');
  });

  it('returns default locale for unknown path segment', () => {
    expect(getLocaleFromUrl(url('/notareal/'))).toBe('en');
  });
});

// ---------------------------------------------------------------------------

describe('getLocalePath', () => {
  it('root for default locale', () => {
    expect(getLocalePath('/', 'en')).toBe('/');
  });

  it('nested path for default locale', () => {
    expect(getLocalePath('/about', 'en')).toBe('/about/');
  });

  it('root for pt-br', () => {
    expect(getLocalePath('/', 'pt-br')).toBe('/pt-br/');
  });

  it('nested path for pt-br', () => {
    expect(getLocalePath('/about', 'pt-br')).toBe('/pt-br/about/');
  });

  it('nested path for de', () => {
    expect(getLocalePath('/about', 'de')).toBe('/de/about/');
  });

  it('strips existing locale prefix when switching to default', () => {
    expect(getLocalePath('/pt-br/about', 'en')).toBe('/about/');
  });

  it('switches locale prefix from pt-br to es', () => {
    expect(getLocalePath('/pt-br/about', 'es')).toBe('/es/about/');
  });

  it('keeps a trailing slash that is already there', () => {
    expect(getLocalePath('/about/', 'de')).toBe('/de/about/');
  });

  it('switches from an address without a trailing slash', () => {
    expect(getLocalePath('/pt-br', 'es')).toBe('/es/');
  });

  it('keeps /en/, which is not a prefix of this site', () => {
    expect(getLocalePath('/en/about/', 'de')).toBe('/de/en/about/');
  });

  it('normalises path without leading slash', () => {
    expect(getLocalePath('about', 'en')).toBe('/about/');
  });

  it('normalises path without leading slash for non-default locale', () => {
    expect(getLocalePath('about', 'fr')).toBe('/fr/about/');
  });

  it('does not strip locale prefix from a path that merely starts with the same letters', () => {
    // '/design' starts with '/de' but is not a locale-prefixed path
    expect(getLocalePath('/design', 'en')).toBe('/design/');
  });
});

// ---------------------------------------------------------------------------

describe('getHtmlLang', () => {
  const cases: [Locale, string][] = [
    ['en', 'en'],
    ['pt-br', 'pt-BR'],
    ['es', 'es'],
    ['zh', 'zh-CN'],
    ['zh-hant', 'zh-TW'],
    ['ja', 'ja'],
    ['fr', 'fr'],
    ['de', 'de'],
    ['ar', 'ar'],
    ['ru', 'ru'],
    ['uk', 'uk'],
  ];

  for (const [locale, expected] of cases) {
    it(`${locale} → ${expected}`, () => {
      expect(getHtmlLang(locale)).toBe(expected);
    });
  }
});

// ---------------------------------------------------------------------------

describe('getLocaleDir', () => {
  it('returns rtl for Arabic', () => {
    expect(getLocaleDir('ar')).toBe('rtl');
  });

  it('returns rtl for Farsi', () => {
    expect(getLocaleDir('fa')).toBe('rtl');
  });

  it('returns rtl for Hebrew', () => {
    expect(getLocaleDir('he')).toBe('rtl');
  });

  it('returns ltr for all non-RTL locales', () => {
    const ltrLocales: Locale[] = ['en', 'pt-br', 'es', 'zh', 'ja', 'fr', 'de', 'ru', 'ko', 'th'];
    for (const locale of ltrLocales) {
      expect(getLocaleDir(locale)).toBe('ltr');
    }
  });
});

// ---------------------------------------------------------------------------

describe('useTranslations', () => {
  it('returns a function', () => {
    expect(typeof useTranslations('en')).toBe('function');
  });

  it('returns correct English translation', () => {
    expect(useTranslations('en')('nav.home')).toBe('Home');
  });

  it('returns locale-specific translation for pt-br', () => {
    const ptHome = useTranslations('pt-br')('nav.home');
    const enHome = useTranslations('en')('nav.home');
    expect(ptHome).not.toBe(enHome);
  });

  it('returns a string for every locale', () => {
    for (const locale of getAllLocales()) {
      const t = useTranslations(locale);
      expect(typeof t('meta.description')).toBe('string');
    }
  });
});

// ---------------------------------------------------------------------------

describe('getOtherLocales', () => {
  it('excludes the active locale', () => {
    expect(getOtherLocales('en')).not.toContain('en');
  });

  it('has length totalLocales - 1', () => {
    expect(getOtherLocales('en')).toHaveLength(Object.keys(languages).length - 1);
  });

  it('excludes pt-br when that is the active locale', () => {
    expect(getOtherLocales('pt-br')).not.toContain('pt-br');
  });

  it('contains all other locales', () => {
    const others = getOtherLocales('en');
    for (const locale of Object.keys(languages) as Locale[]) {
      if (locale !== 'en') expect(others).toContain(locale);
    }
  });
});

// ---------------------------------------------------------------------------

describe('getAllLocales', () => {
  it('returns all 39 locales', () => {
    expect(getAllLocales()).toHaveLength(39);
  });

  it('contains all expected locale codes', () => {
    const locales = getAllLocales();
    for (const locale of Object.keys(languages) as Locale[]) {
      expect(locales).toContain(locale);
    }
  });

  it('includes the default locale', () => {
    expect(getAllLocales()).toContain(defaultLocale);
  });
});

// ---------------------------------------------------------------------------

describe('getStaticLocalePaths', () => {
  const paths = getStaticLocalePaths();

  it('returns one entry per locale', () => {
    expect(paths).toHaveLength(getAllLocales().length);
  });

  it('default locale entry has params.locale === undefined', () => {
    const entry = paths.find((p) => p.props.locale === defaultLocale);
    expect(entry).toBeDefined();
    expect(entry?.params.locale).toBeUndefined();
  });

  it('non-default locale entries have params.locale matching props.locale', () => {
    const nonDefault = paths.filter((p) => p.props.locale !== defaultLocale);
    for (const entry of nonDefault) {
      expect(entry.params.locale).toBe(entry.props.locale);
    }
  });

  it('all entries have props.locale defined', () => {
    for (const entry of paths) {
      expect(entry.props.locale).toBeDefined();
    }
  });

  it('non-default entries cover all non-default locales', () => {
    const nonDefaultLocales = getAllLocales().filter((l) => l !== defaultLocale);
    type LocaleParam = (typeof paths)[number]['params']['locale'];
    const nonDefaultParams = paths
      .map((p) => p.params.locale)
      .filter((l): l is Exclude<LocaleParam, undefined> => l !== undefined);
    expect(nonDefaultParams.sort()).toEqual(nonDefaultLocales.sort());
  });
});

// ---------------------------------------------------------------------------

describe('browserLocaleMap', () => {
  const targets = new Set(browserLocaleMap.map(([, locale]) => locale));
  const prefixes = browserLocaleMap.map(([prefix]) => prefix);

  it('every locale has a browser language', () => {
    for (const locale of getAllLocales()) {
      expect(targets, `locale '${locale}' has no entry in browserLocaleMap`).toContain(locale);
    }
  });

  it('has no duplicate browser language prefixes', () => {
    const unique = new Set(prefixes);
    expect(prefixes).toHaveLength(unique.size);
  });

  it('all target locales exist in the languages map', () => {
    for (const [, target] of browserLocaleMap) {
      expect(getAllLocales()).toContain(target);
    }
  });

  it('specific prefixes appear before their generic equivalents', () => {
    // 'pt-br' must come before 'pt', and 'zh-tw' etc. before 'zh'
    const ptBrIdx = prefixes.indexOf('pt-br');
    const ptIdx = prefixes.indexOf('pt');
    expect(ptBrIdx).toBeLessThan(ptIdx);

    const zhTwIdx = prefixes.indexOf('zh-tw');
    const zhIdx = prefixes.indexOf('zh');
    expect(zhTwIdx).toBeLessThan(zhIdx);

    const zhHantIdx = prefixes.indexOf('zh-hant');
    expect(zhHantIdx).toBeLessThan(zhIdx);
  });
});

// ---------------------------------------------------------------------------

describe('matchBrowserLanguage', () => {
  it('matches pt-BR to pt-br (region code before generic)', () => {
    expect(matchBrowserLanguage('pt-BR')).toBe('pt-br');
  });

  it('matches zh-TW to zh-hant (script/region code before generic zh)', () => {
    expect(matchBrowserLanguage('zh-TW')).toBe('zh-hant');
  });

  it('matches generic pt to pt (European Portuguese)', () => {
    expect(matchBrowserLanguage('pt')).toBe('pt');
  });

  it('matches a bare 2-letter code', () => {
    expect(matchBrowserLanguage('de')).toBe('de');
  });

  it('matches a region-suffixed code via prefix', () => {
    expect(matchBrowserLanguage('de-DE')).toBe('de');
  });

  it('matches Norwegian generic to Bokmål', () => {
    expect(matchBrowserLanguage('no')).toBe('nb');
  });

  it('returns null for an unrecognized language', () => {
    expect(matchBrowserLanguage('xx-YY')).toBeNull();
  });

  it.each([
    ['en-GB', 'en'],
    ['zh-HK', 'zh-hant'],
    ['zh-MO', 'zh-hant'],
    ['zh-Hant-HK', 'zh-hant'],
    ['zh-Hans-HK', 'zh'],
    ['zh-CN', 'zh'],
    ['nn', 'nb'],
    ['nn-NO', 'nb'],
    ['pt-AO', 'pt'],
    ['fil', null],
    ['', null],
  ])('matches %s to %s', (language, expected) => {
    expect(matchBrowserLanguage(language)).toBe(expected);
  });

  it('is case-insensitive', () => {
    expect(matchBrowserLanguage('PT-BR')).toBe('pt-br');
  });
});

// ---------------------------------------------------------------------------

describe.each(['/', '/wiRedPanda/'])('addresses under BASE_URL %s', (baseUrl) => {
  const base = baseUrl.slice(0, -1);
  beforeEach(() => vi.stubEnv('BASE_URL', baseUrl));
  afterEach(() => vi.unstubAllEnvs());

  it('finds the locale after the base path', () => {
    expect(getLocaleFromUrl(url(`${base}/`))).toBe('en');
    expect(getLocaleFromUrl(url(`${base}/about/`))).toBe('en');
    expect(getLocaleFromUrl(url(`${base}/pt-br/about/`))).toBe('pt-br');
  });

  it('switches the locale and keeps the base path', () => {
    expect(getLocalePath(`${base}/about/`, 'de')).toBe(`${base}/de/about/`);
    expect(getLocalePath(`${base}/pt-br/about/`, 'de')).toBe(`${base}/de/about/`);
    expect(getLocalePath(`${base}/pt-br/`, 'en')).toBe(`${base}/`);
    expect(getLocalePath('/about/', 'de')).toBe(`${base}/de/about/`);
    expect(getLocalePath(base, 'de')).toBe(`${base}/de/`);
  });
});

it('only strips the base path as a whole segment', () => {
  vi.stubEnv('BASE_URL', '/wiRedPanda/');
  expect(getLocalePath('/wiRedPandaOther/', 'de')).toBe('/wiRedPanda/de/wiRedPandaOther/');
  vi.unstubAllEnvs();
});

it('every locale has a flag that exists', () => {
  for (const locale of getAllLocales()) {
    const [collection, name] = localeFlags[locale].split(':');
    expect(collection, locale).toBe('circle-flags');
    expect(icons.icons, locale).toHaveProperty(String(name));
  }
});

describe('isLocale', () => {
  it('accepts only the locales of this site', () => {
    expect(isLocale('pt-br')).toBe(true);
    expect(isLocale('en')).toBe(true);
    for (const value of ['', 'xx', 'toString', null, undefined])
      expect(isLocale(value)).toBe(false);
  });
});
