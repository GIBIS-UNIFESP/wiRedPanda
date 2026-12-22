import { isLocale, matchBrowserLanguage, type Locale } from '../i18n/locales';
import { readStorage, writeStorage } from './storage';

const STORAGE_KEY = 'locale';

/**
 * The language a visitor wants: the one they chose on this site, or else the
 * first of their browser's languages that the site has.
 */
export function preferredLocale(
  saved: string | null,
  browserLanguages: readonly string[]
): Locale | null {
  if (isLocale(saved)) return saved;
  for (const language of browserLanguages) {
    const match = matchBrowserLanguage(language);
    if (match) return match;
  }
  return null;
}

/**
 * The language to offer on a page, or `null` for none. Visitors who already
 * chose a language, or closed the banner, aren't asked again.
 */
export function suggestLocale(
  current: Locale,
  saved: string | null,
  browserLanguages: readonly string[]
): Locale | null {
  if (isLocale(saved)) return null;
  const preferred = preferredLocale(null, browserLanguages);
  return preferred === current ? null : preferred;
}

export const readLocaleChoice = () => readStorage('localStorage', STORAGE_KEY);

export const saveLocaleChoice = (locale: Locale) => {
  writeStorage('localStorage', STORAGE_KEY, locale);
};
