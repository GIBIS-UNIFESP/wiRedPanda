import en from './en';
import ptBr from './pt-br';
import es from './es';
import zh from './zh';
import ja from './ja';
import fr from './fr';
import de from './de';
import ar from './ar';
import bg from './bg';
import bn from './bn';
import cs from './cs';
import da from './da';
import el from './el';
import et from './et';
import fa from './fa';
import fi from './fi';
import he from './he';
import hi from './hi';
import hr from './hr';
import hu from './hu';
import id from './id';
import it from './it';
import ko from './ko';
import lt from './lt';
import lv from './lv';
import ms from './ms';
import nb from './nb';
import nl from './nl';
import pl from './pl';
import pt from './pt';
import ro from './ro';
import ru from './ru';
import sk from './sk';
import sv from './sv';
import th from './th';
import tr from './tr';
import uk from './uk';
import vi from './vi';
import zhHant from './zh-hant';

import type { Locale } from './locales';

export * from './locales';

export type TranslationKey = keyof typeof en;

const translations: Record<Locale, Record<TranslationKey, string>> = {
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
 * Get the translation function for a specific locale.
 */
export function useTranslations(locale: Locale) {
  return function t(key: TranslationKey): string {
    return translations[locale][key];
  };
}
