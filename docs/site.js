"use strict";

const root = document.documentElement;
root.classList.add("js");

const themeKey = "cp-algorithms-theme";
const themeButtons = [...document.querySelectorAll("[data-theme-toggle]")];

function setTheme(theme) {
  root.dataset.theme = theme;
  const dark = theme === "dark";
  for (const button of themeButtons) {
    button.setAttribute("aria-label", "Dark theme");
    button.setAttribute("aria-pressed", String(dark));
    button.title = dark ? "Use light theme" : "Use dark theme";
  }
}

let savedTheme;
try {
  savedTheme = window.localStorage.getItem(themeKey);
} catch {
  // The in-page toggle also works when storage is unavailable.
}
setTheme(savedTheme === "dark" ? "dark" : "light");

for (const button of themeButtons) {
  button.addEventListener("click", () => {
    const theme = root.dataset.theme === "dark" ? "light" : "dark";
    setTheme(theme);
    try {
      window.localStorage.setItem(themeKey, theme);
    } catch {
      // Keep the selected theme for this page when storage is unavailable.
    }
  });
}

const menuButton = document.querySelector("[data-menu-toggle]");
const sidebar = document.getElementById("site-sidebar");

if (menuButton && sidebar) {
  const menuIsOpen = () => root.hasAttribute("data-sidebar-open");
  const menuIsVisible = () => menuButton.getClientRects().length > 0;
  const sidebarItems = () => [...sidebar.querySelectorAll(
    "a[href], button, input, select, textarea, summary, [tabindex]"
  )].filter(item => item.tabIndex >= 0 && !item.disabled &&
    item.getClientRects().length > 0 && window.getComputedStyle(item).visibility === "visible");

  function setMenu(open, restoreFocus = false) {
    root.toggleAttribute("data-sidebar-open", open);
    menuButton.setAttribute("aria-expanded", String(open));
    if (open) {
      (sidebarItems()[0] || menuButton).focus();
    } else if (restoreFocus && menuIsVisible()) {
      menuButton.focus();
    }
  }

  menuButton.setAttribute("aria-controls", sidebar.id);
  setMenu(false);

  menuButton.addEventListener("click", () => {
    if (menuIsVisible()) setMenu(!menuIsOpen(), true);
  });
  for (const closer of document.querySelectorAll("[data-sidebar-close]")) {
    closer.addEventListener("click", () => {
      if (menuIsOpen()) setMenu(false, true);
    });
  }
  sidebar.addEventListener("click", event => {
    if (menuIsOpen() && event.target instanceof Element && event.target.closest("a[href]")) {
      setMenu(false, true);
    }
  });
  document.addEventListener("keydown", event => {
    if (!menuIsOpen() || event.defaultPrevented) return;
    if (event.key === "Escape") {
      event.preventDefault();
      setMenu(false, true);
    } else if (event.key === "Tab") {
      const items = [menuButton, ...sidebarItems()];
      const current = items.indexOf(document.activeElement);
      const direction = event.shiftKey ? -1 : 1;
      const next = current === -1
        ? (event.shiftKey ? items.length - 1 : 0)
        : (current + direction + items.length) % items.length;
      event.preventDefault();
      items[next].focus();
    }
  });
  window.addEventListener("resize", () => {
    if (menuIsOpen() && !menuIsVisible()) setMenu(false);
  });
}

const filter = document.querySelector("[data-filter]");
if (filter) {
  const input = filter.querySelector("input");
  const status = filter.querySelector("output");
  const groups = [...document.querySelectorAll("[data-search-group]")].map(section => ({
    section,
    items: [...section.querySelectorAll("[data-search-item]")].map(node => ({
      node,
      text: (node.textContent + " " + (node.dataset.keywords || "")).toLowerCase(),
    })),
  }));

  function applyFilter() {
    const terms = input.value.toLowerCase().trim().split(/\s+/).filter(Boolean);
    filter.toggleAttribute("data-searching", terms.length > 0);
    const matches = new Set();
    for (const { section, items } of groups) {
      let visible = 0;
      for (const { node, text } of items) {
        const matchesAll = terms.every(term => text.includes(term));
        node.hidden = !matchesAll;
        if (matchesAll) {
          visible += 1;
          matches.add(node.dataset.searchKey || node);
        }
      }
      section.hidden = visible === 0;
    }
    if (status) status.textContent = terms.length ? matches.size + (matches.size === 1 ? " match" : " matches") : "";
  }

  if (input) {
    const query = new URLSearchParams(window.location.search).get("q");
    if (query !== null) {
      input.value = query;
      for (const headerInput of document.querySelectorAll("[data-global-search] input[name=q]")) {
        headerInput.value = query;
      }
    }
    input.addEventListener("input", applyFilter);
    applyFilter();
    filter.hidden = false;
  }
}

const printSheet = document.querySelector("[data-print-sheet]");
if (printSheet) {
  printSheet.hidden = false;
  printSheet.addEventListener("click", () => window.print());
}

const codeLanguageKey = "cp-algorithms-code-language";
const guideViewKey = "cp-algorithms-guide-view";
const codeTabGroups = new Map();

function savedCodePreference() {
  try {
    const language = window.localStorage.getItem(codeLanguageKey);
    const guideView = window.localStorage.getItem(guideViewKey);
    return {
      language: language === "python" ? "python" : "cpp",
      compare: guideView === "compare" || (guideView === null && language === null),
    };
  } catch {
    return null;
  }
}

function panelLanguage(panel) {
  return panel.id.split("-").at(-1);
}

function preferredCodeView(group, preference) {
  return preference.compare && group.hasAttribute("data-code-compare") ? "compare" : preference.language;
}

function chooseCodeView(group, view) {
  for (const [target, select] of codeTabGroups) {
    if (view !== "compare" || target.hasAttribute("data-code-compare")) select(view);
  }
  try {
    if (view !== "compare") window.localStorage.setItem(codeLanguageKey, view);
    if (group.hasAttribute("data-code-compare")) {
      window.localStorage.setItem(guideViewKey, view === "compare" ? "compare" : "language");
    }
  } catch {
    // Language tabs also work when storage is unavailable.
  }
}

const initialCodePreference = savedCodePreference() ?? { language: "cpp", compare: true };

for (const group of document.querySelectorAll("[data-code-tabs]")) {
  const tabList = group.querySelector('[role="tablist"]');
  const tabs = [...tabList.querySelectorAll('[role="tab"]')].map(tab => {
    const panel = document.getElementById(tab.getAttribute("aria-controls"));
    return { tab, panel, language: panelLanguage(panel) };
  });

  function select(language) {
    for (const entry of tabs) {
      const { tab, panel } = entry;
      const active = entry.language === language;
      tab.setAttribute("aria-selected", String(active));
      tab.tabIndex = active ? 0 : -1;
      panel.hidden = !active;
    }
  }

  tabs.forEach(({ tab, panel, language }, index) => {
    panel.setAttribute("role", "tabpanel");
    panel.setAttribute("aria-labelledby", tab.id);
    panel.tabIndex = 0;
    tab.addEventListener("focus", () => {
      if (tab.getAttribute("aria-selected") === "false") chooseCodeView(group, language);
    });
    tab.addEventListener("click", () => chooseCodeView(group, language));
    tab.addEventListener("keydown", event => {
      let next;
      switch (event.key) {
        case "ArrowLeft": next = (index + tabs.length - 1) % tabs.length; break;
        case "ArrowRight": next = (index + 1) % tabs.length; break;
        case "Home": next = 0; break;
        case "End": next = tabs.length - 1; break;
        default: return;
      }
      event.preventDefault();
      tabs[next].tab.focus();
    });
  });
  codeTabGroups.set(group, select);
  select(preferredCodeView(group, initialCodePreference));
  tabList.hidden = false;
}

if (codeTabGroups.size) {
  function revealCodeTarget(scroll = true) {
    let id;
    try {
      id = decodeURIComponent(window.location.hash.slice(1));
    } catch {
      return;
    }
    const target = document.getElementById(id);
    const panel = target?.closest(".code-language");
    const group = panel?.closest("[data-code-tabs]");
    if (!codeTabGroups.has(group)) return;
    codeTabGroups.get(group)(panelLanguage(panel));
    const source = target.closest("details.code-source");
    if (source) source.open = true;
    if (scroll) requestAnimationFrame(() => (target === panel ? group : target).scrollIntoView());
  }
  revealCodeTarget();
  window.addEventListener("hashchange", () => revealCodeTarget());
  window.addEventListener("pageshow", event => {
    if (!event.persisted) return;
    const preference = savedCodePreference();
    if (preference === null) return;
    for (const [group, select] of codeTabGroups) select(preferredCodeView(group, preference));
    revealCodeTarget(false);
  });
  document.addEventListener("click", event => {
    const link = event.target instanceof Element && event.target.closest('a[href^="#"]');
    if (!link || event.defaultPrevented) return;
    const unmodifiedClick = event.button === 0 && !event.altKey && !event.ctrlKey && !event.metaKey && !event.shiftKey;
    if (link.classList.contains("code-dry-run-link") && unmodifiedClick) {
      event.preventDefault();
      // A queued hashchange could replace a tab selection made immediately after the jump.
      if (link.hash !== window.location.hash) window.history.pushState(null, "", link.hash);
      revealCodeTarget();
      document.getElementById(link.hash.slice(1))?.focus({ preventScroll: true });
    } else if (link.hash === window.location.hash) {
      revealCodeTarget();
    }
  });
}

if (navigator.clipboard?.writeText) {
  const status = document.querySelector("#copy-status");
  for (const button of document.querySelectorAll("[data-copy]")) {
    const code = document.getElementById(button.dataset.copy);
    if (!code) continue;
    button.hidden = false;
    button.addEventListener("click", async () => {
      try {
        await navigator.clipboard.writeText(code.textContent);
        if (status) status.textContent = "Code copied.";
      } catch {
        if (status) status.textContent = "Select the code to copy it manually.";
      }
    });
  }
}
