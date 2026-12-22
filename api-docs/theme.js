/*
 * Light and dark mode for the API docs, shared with the rest of the site: both use the
 * "theme" key of localStorage. doxygen-header.html loads this in <head>, so the theme is
 * set before the first paint.
 *
 * One of the two classes is always set, because doxygen-awesome.css follows the system's
 * preference when neither is.
 */
(() => {
  const root = document.documentElement;
  const systemPrefersDark = window.matchMedia('(prefers-color-scheme: dark)');
  let unsaved = null; // The choice, when the browser blocks storage

  function readChoice() {
    try {
      return localStorage.getItem('theme') ?? unsaved;
    } catch {
      return unsaved;
    }
  }

  function apply() {
    const choice = readChoice();
    const isDark = choice === 'dark' || (!choice && systemPrefersDark.matches);
    root.classList.toggle('dark-mode', isDark);
    root.classList.toggle('light-mode', !isDark);
    document.getElementById('theme-toggle')?.setAttribute('aria-pressed', String(isDark));
  }

  function toggle() {
    const choice = root.classList.contains('dark-mode') ? 'light' : 'dark';
    unsaved = choice;
    try {
      localStorage.setItem('theme', choice);
    } catch {
      // Storage is blocked: the choice lasts until the page is closed
    }
    apply();
  }

  try {
    // Left by the toggle that these docs used before
    localStorage.removeItem('prefers-light-mode-in-dark-mode');
    localStorage.removeItem('prefers-dark-mode-in-light-mode');
  } catch {
    // Storage is blocked
  }

  apply();
  systemPrefersDark.addEventListener('change', apply);
  window.addEventListener('storage', apply); // Changed in another tab
  window.addEventListener('pageshow', apply); // Back from a page where it was changed
  document.addEventListener('DOMContentLoaded', () => {
    const button = document.getElementById('theme-toggle');
    button.addEventListener('click', toggle);
    button.hidden = false;
    apply();
  });
})();
