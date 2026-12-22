/// <reference types="astro/client" />

export {};

declare global {
  interface Window {
    /** Left by Umami's script while it loads; use `track()` from src/lib/analytics.ts instead. */
    umami?: {
      track: (event: string, data?: Record<string, unknown>) => void;
    };
    /** Guards the astro:before-swap theme listener against re-registration on SPA navigations. */
    __themeTransitionSetup?: true;
  }
}
