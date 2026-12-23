import { expect, it, vi } from 'vitest';
import en from './texts/en.json';
import { useTranslations } from './index';

// A language where translators have done one text, left one empty and not reached the others
vi.mock('./texts/de.json', () => ({ default: { 'nav.home': 'Startseite', 'nav.download': '' } }));

it('shows the English text where there is no translation', () => {
  const t = useTranslations('de');
  expect(t('nav.home')).toBe('Startseite');
  expect(t('nav.download')).toBe(en['nav.download']);
  expect(t('nav.about')).toBe(en['nav.about']);
});
