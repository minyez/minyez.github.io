const ATTR_DISPLAY = 'sidebar-display';
const ATTR_HIDDEN = 'sidebar-hidden';
const $sidebar = document.getElementById('sidebar');
const $trigger = document.getElementById('sidebar-trigger');
const $mask = document.getElementById('mask');
const desktop = window.matchMedia('(min-width: 850px)');

class SidebarUtil {
  static #isExpanded =
    desktop.matches && !document.documentElement.hasAttribute(ATTR_HIDDEN);

  static toggle() {
    this.#isExpanded = !this.#isExpanded;
    this.render();
  }

  static reset() {
    this.#isExpanded = desktop.matches;
    this.render();
  }

  static render() {
    const expanded = this.#isExpanded;
    const overlay = !desktop.matches && expanded;

    document.body.toggleAttribute(ATTR_DISPLAY, overlay);
    document.documentElement.toggleAttribute(
      ATTR_HIDDEN,
      desktop.matches && !expanded
    );
    $sidebar.classList.toggle('z-2', overlay);
    $sidebar.inert = !expanded;
    $mask.classList.toggle('d-none', !overlay);
    $trigger.setAttribute('aria-expanded', String(expanded));

    if (desktop.matches) {
      try {
        sessionStorage.setItem('chirpy-sidebar-expanded', String(expanded));
      } catch {
        // Keep navigation usable when browser storage is unavailable.
      }
    }
  }
}

export function initSidebar() {
  $trigger.onclick = $mask.onclick = () => SidebarUtil.toggle();
  desktop.addEventListener('change', () => SidebarUtil.reset());
  SidebarUtil.render();
}
