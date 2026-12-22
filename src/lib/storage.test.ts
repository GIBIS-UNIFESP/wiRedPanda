import { afterEach, beforeEach, describe, expect, it, vi } from 'vitest';

/** A fresh copy of the module for each test, because it keeps values in memory. */
const load = () => import('./storage');

const fakeArea = (stored: Record<string, string> = {}) => ({
  getItem: vi.fn((key: string) => stored[key] ?? null),
  setItem: vi.fn((key: string, value: string) => void (stored[key] = value)),
});

beforeEach(() => {
  vi.resetModules();
});

afterEach(() => {
  vi.unstubAllGlobals();
});

describe('when storage works', () => {
  it('reads and writes the chosen area only', async () => {
    const localStorage = fakeArea();
    const sessionStorage = fakeArea();
    vi.stubGlobal('window', { localStorage, sessionStorage });
    const { readStorage, writeStorage } = await load();

    writeStorage('localStorage', 'theme', 'dark');

    expect(readStorage('localStorage', 'theme')).toBe('dark');
    expect(readStorage('sessionStorage', 'theme')).toBeNull();
    expect(readStorage('localStorage', 'locale')).toBeNull();
    expect(sessionStorage.setItem).not.toHaveBeenCalled();
  });

  it('keeps nothing in memory, so a value deleted elsewhere is gone', async () => {
    const stored: Record<string, string> = {};
    vi.stubGlobal('window', { localStorage: fakeArea(stored) });
    const { readStorage, writeStorage } = await load();

    writeStorage('localStorage', 'theme', 'dark');
    delete stored['theme'];

    expect(readStorage('localStorage', 'theme')).toBeNull();
  });

  it('remembers a value that does not fit', async () => {
    const localStorage = fakeArea();
    localStorage.setItem.mockImplementation(() => {
      throw new DOMException('Full', 'QuotaExceededError');
    });
    vi.stubGlobal('window', { localStorage });
    const { readStorage, writeStorage } = await load();

    writeStorage('localStorage', 'theme', 'dark');

    expect(readStorage('localStorage', 'theme')).toBe('dark');
  });

  it('returns an empty value as it is', async () => {
    vi.stubGlobal('window', { localStorage: fakeArea({ theme: '' }) });
    const { readStorage } = await load();
    expect(readStorage('localStorage', 'theme')).toBe('');
  });
});

describe('when the browser blocks storage', () => {
  beforeEach(() => {
    vi.stubGlobal('window', {
      get localStorage(): Storage {
        throw new DOMException('Blocked', 'SecurityError');
      },
      get sessionStorage(): Storage {
        throw new DOMException('Blocked', 'SecurityError');
      },
    });
  });

  it('remembers values until the page closes', async () => {
    const { readStorage, writeStorage } = await load();
    expect(readStorage('localStorage', 'theme')).toBeNull();

    writeStorage('localStorage', 'theme', 'dark');

    expect(readStorage('localStorage', 'theme')).toBe('dark');
  });

  it('keeps areas and keys apart', async () => {
    const { readStorage, writeStorage } = await load();
    writeStorage('localStorage', 'theme', 'dark');
    expect(readStorage('sessionStorage', 'theme')).toBeNull();
    expect(readStorage('localStorage', 'locale')).toBeNull();
  });
});
