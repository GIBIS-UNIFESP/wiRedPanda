import { describe, expect, it } from 'vitest';
import en from './texts/en.json';
import { getAllLocales, type TranslationKey } from './index';

const keys = Object.keys(en) as TranslationKey[];
const others = getAllLocales().filter((locale) => locale !== 'en');
const markers = (text: string) => (text.match(/\{\w+\}|[[\]]/g) ?? []).sort();

const files = import.meta.glob<Record<string, string>>('./texts/*.json', {
  eager: true,
  import: 'default',
});

it('every English text is there', () => {
  expect(Object.entries(en).filter(([, text]) => !text.trim())).toEqual([]);
});

it('there is one file for each language', () => {
  const names = Object.keys(files).map((path) => path.replace(/^.*\/|\.json$/g, ''));
  expect(names.sort()).toEqual(getAllLocales().sort());
});

describe.each(others)('texts in %s', (locale) => {
  const texts = files[`./texts/${locale}.json`] ?? {};
  // Missing and empty texts are fine: translators add them later, and the site shows English until then
  const translated = keys.flatMap((key) => {
    const text = texts[key];
    return text?.trim() ? [{ key, text }] : [];
  });

  it('only have keys that the English ones have', () => {
    expect(Object.keys(texts).filter((key) => !(key in en))).toEqual([]);
  });

  it('have the same placeholders and link marks as the English ones', () => {
    for (const { key, text } of translated) expect(markers(text), key).toEqual(markers(en[key]));
  });

  it('never mix Latin and Cyrillic letters in a word', () => {
    const mixed = /\p{Script=Latin}\p{Script=Cyrillic}|\p{Script=Cyrillic}\p{Script=Latin}/u;
    for (const { key, text } of translated) expect(text, key).not.toMatch(mixed);
  });

  it('are translated, except where the same text is right', () => {
    const same = translated.filter(
      ({ key, text }) => text === en[key] && !SAME_AS_ENGLISH[key]?.(locale)
    );
    expect(same).toEqual([]);
  });
});

/** Texts that may be identical to the English one, and in which languages. */
const everywhere = () => true;
const only =
  (...locales: string[]) =>
  (locale: string) =>
    locales.includes(locale);
const SAME_AS_ENGLISH: Partial<Record<TranslationKey, (locale: string) => boolean>> = {
  'nav.home': only('it', 'nl'),
  'home.title': only('it', 'nl'),
  'nav.download': only('da'),
  'download.title': only('da'),
  'nav.github': everywhere,
  'download.windows': everywhere,
  'download.linux': everywhere,
  'download.macos': everywhere,
  'download.x86_64': everywhere,
  'download.arm64': everywhere,
  'download.universal': only('de', 'es', 'fr', 'id', 'ms', 'pt', 'pt-br', 'ro'),
  'about.campusAlt': only('da', 'hu', 'nb', 'sv'),
  'footer.unifespAlt': only('et'),
  'footer.gibisAlt': only('et'),
  '404.title': everywhere,
};
