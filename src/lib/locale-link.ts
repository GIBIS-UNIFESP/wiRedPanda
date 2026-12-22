import type { Locale } from '../i18n/locales';
import { saveLocaleChoice } from './locale-suggestion';

interface Options {
  /** Carry the current query string and hash over to the other language. */
  keepAddress: boolean;
  signal: AbortSignal;
}

/** Make a link to another language remember the choice when it's followed. */
export function setUpLocaleLink(link: HTMLAnchorElement, locale: Locale, options: Options): void {
  const { keepAddress, signal } = options;
  const follow = () => {
    saveLocaleChoice(locale);
    if (!keepAddress) return;
    link.search = window.location.search;
    link.hash = window.location.hash;
  };
  link.addEventListener('click', follow, { signal });
  // Opening the link in a new tab with the middle button
  link.addEventListener(
    'auxclick',
    (event) => {
      if (event.button === 1) follow();
    },
    { signal }
  );
}
