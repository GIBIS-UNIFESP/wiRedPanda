/**
 * Browser storage that never throws. When the browser denies access to it,
 * values are kept in memory, so they last until the visitor leaves the site.
 */
type StorageArea = 'localStorage' | 'sessionStorage';

const memory = new Map<string, string>();

export function readStorage(area: StorageArea, key: string): string | null {
  try {
    const value = window[area].getItem(key);
    if (value !== null) return value;
  } catch {
    // Storage is blocked
  }
  return memory.get(`${area}:${key}`) ?? null;
}

export function writeStorage(area: StorageArea, key: string, value: string): void {
  try {
    window[area].setItem(key, value);
  } catch {
    memory.set(`${area}:${key}`, value);
  }
}
