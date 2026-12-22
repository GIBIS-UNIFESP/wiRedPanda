/**
 * Umami analytics. Each maintainer has their own dashboard, and every page view
 * and event goes to all of them.
 */
type Tracker = NonNullable<Window['umami']>;
type EventData = Record<string, unknown>;

const SCRIPT_URL = 'https://cloud.umami.is/script.js';
const WEBSITE_IDS = [
  '8cf1c01a-4505-4de2-a5ea-0facfe5a71dd',
  'fe7ce6ae-37b9-4b74-852f-12535d614ff7',
];

let trackers: Tracker[] | null = null;
let queue: [string, EventData | undefined][] = [];
let started = false;

/**
 * Load one tracker. Umami's script reads one website id from its own tag and
 * only installs itself when `window.umami` doesn't exist, so take the object it
 * leaves there and remove it again for the next one.
 */
function loadTracker(websiteId: string): Promise<Tracker | null> {
  return new Promise((resolve) => {
    const script = document.createElement('script');
    script.src = SCRIPT_URL;
    script.dataset['websiteId'] = websiteId;
    script.onload = () => {
      const tracker = window.umami ?? null;
      delete window.umami;
      resolve(tracker);
    };
    script.onerror = () => {
      resolve(null);
    };
    document.head.appendChild(script);
  });
}

async function loadTrackers(): Promise<void> {
  const loaded: Tracker[] = [];
  for (const id of WEBSITE_IDS) {
    const tracker = await loadTracker(id);
    if (tracker) loaded.push(tracker);
  }
  trackers = loaded;
  for (const [event, data] of queue) track(event, data);
  queue = [];
}

/** Record an event. Events that come before the trackers are ready are sent later. */
export function track(event: string, data?: EventData): void {
  if (!started) return;
  if (!trackers) {
    queue.push([event, data]);
    return;
  }
  for (const tracker of trackers) tracker.track(event, data);
}

/** Start the trackers once the page has finished loading, unless the visitor asked not to be tracked. */
export function startAnalytics(): void {
  if (started) return;
  if (navigator.doNotTrack === '1') {
    console.info('Analytics disabled to respect Do Not Track preference.');
    return;
  }
  started = true;
  if (document.readyState === 'complete') void loadTrackers();
  else window.addEventListener('load', () => void loadTrackers(), { once: true });
}
