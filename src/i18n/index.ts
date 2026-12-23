import en from './texts/en.json';
import ptBr from './texts/pt-br.json';
import es from './texts/es.json';
import zh from './texts/zh.json';
import ja from './texts/ja.json';
import fr from './texts/fr.json';
import de from './texts/de.json';
import ar from './texts/ar.json';
import bg from './texts/bg.json';
import bn from './texts/bn.json';
import cs from './texts/cs.json';
import da from './texts/da.json';
import el from './texts/el.json';
import et from './texts/et.json';
import fa from './texts/fa.json';
import fi from './texts/fi.json';
import he from './texts/he.json';
import hi from './texts/hi.json';
import hr from './texts/hr.json';
import hu from './texts/hu.json';
import id from './texts/id.json';
import it from './texts/it.json';
import ko from './texts/ko.json';
import lt from './texts/lt.json';
import lv from './texts/lv.json';
import ms from './texts/ms.json';
import nb from './texts/nb.json';
import nl from './texts/nl.json';
import pl from './texts/pl.json';
import pt from './texts/pt.json';
import ro from './texts/ro.json';
import ru from './texts/ru.json';
import sk from './texts/sk.json';
import sv from './texts/sv.json';
import th from './texts/th.json';
import tr from './texts/tr.json';
import uk from './texts/uk.json';
import vi from './texts/vi.json';
import zhHant from './texts/zh-hant.json';

import type { Locale } from './locales';

export * from './locales';

export type TranslationKey = keyof typeof en;

// Translators may not have reached every text yet
const translations: Record<Locale, Partial<Record<TranslationKey, string>>> = {
  en,
  'pt-br': ptBr,
  es,
  zh,
  ja,
  fr,
  de,
  ar,
  bg,
  bn,
  cs,
  da,
  el,
  et,
  fa,
  fi,
  he,
  hi,
  hr,
  hu,
  id,
  it,
  ko,
  lt,
  lv,
  ms,
  nb,
  nl,
  pl,
  pt,
  ro,
  ru,
  sk,
  sv,
  th,
  tr,
  uk,
  vi,
  'zh-hant': zhHant,
};

/**
 * Get the translation function for a specific locale. Texts without a translation are in English.
 */
export function useTranslations(locale: Locale) {
  return function t(key: TranslationKey): string {
    const text = translations[locale][key];
    return text?.trim() ? text : en[key];
  };
}
