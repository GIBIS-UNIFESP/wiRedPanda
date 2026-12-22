import { describe, expect, it } from 'vitest';
import { preferredLocale, suggestLocale } from './locale-suggestion';

describe('preferredLocale', () => {
  it('prefers the saved choice', () => {
    expect(preferredLocale('de', ['pt-BR'])).toBe('de');
    expect(preferredLocale('en', ['pt-BR'])).toBe('en');
  });

  it('ignores a saved value that is not a locale', () => {
    expect(preferredLocale('xx', ['pt-BR'])).toBe('pt-br');
  });

  it('takes the first browser language that the site has', () => {
    expect(preferredLocale(null, ['ca', 'es-ES', 'de'])).toBe('es');
    expect(preferredLocale(null, ['en-US', 'de'])).toBe('en');
  });

  it('returns null when there is none', () => {
    expect(preferredLocale(null, ['ca', 'fil'])).toBeNull();
    expect(preferredLocale(null, [])).toBeNull();
  });
});

describe('suggestLocale', () => {
  it("offers the visitor's language on a page in another one", () => {
    expect(suggestLocale('en', null, ['pt-BR', 'en'])).toBe('pt-br');
    expect(suggestLocale('pt-br', null, ['en-US'])).toBe('en');
  });

  it('offers nothing when the page is already in it', () => {
    expect(suggestLocale('en', null, ['en-GB', 'de'])).toBeNull();
    expect(suggestLocale('es', null, ['ca', 'es'])).toBeNull();
  });

  it('offers nothing when no browser language is available', () => {
    expect(suggestLocale('en', null, ['fil'])).toBeNull();
  });

  it('offers nothing after the visitor made a choice', () => {
    expect(suggestLocale('en', 'en', ['pt-BR'])).toBeNull();
    expect(suggestLocale('pt-br', 'de', ['en'])).toBeNull();
  });
});
