/**
 * Make a button open and close a panel. Escape closes it and returns focus to
 * the button; clicking outside or tabbing out also closes it, so opening one
 * menu closes any other. All listeners end with `signal`.
 */
export function setUpDisclosure(
  button: HTMLElement,
  panel: HTMLElement,
  signal: AbortSignal,
  onToggle?: (open: boolean) => void
): void {
  const isOpen = () => !panel.classList.contains('hidden');
  const isInside = (target: EventTarget | null) =>
    target instanceof Node && (button.contains(target) || panel.contains(target));

  function setOpen(open: boolean) {
    panel.classList.toggle('hidden', !open);
    button.setAttribute('aria-expanded', String(open));
    onToggle?.(open);
  }

  button.addEventListener(
    'click',
    () => {
      setOpen(!isOpen());
    },
    { signal }
  );
  document.addEventListener(
    'click',
    (event) => {
      if (isOpen() && !isInside(event.target)) setOpen(false);
    },
    { signal }
  );
  document.addEventListener(
    'keydown',
    (event) => {
      if (event.key !== 'Escape' || !isOpen()) return;
      setOpen(false);
      button.focus();
    },
    { signal }
  );
  document.addEventListener(
    'focusin',
    (event) => {
      if (isOpen() && !isInside(event.target)) setOpen(false);
    },
    { signal }
  );
}
