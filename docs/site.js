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
    let matches = 0;
    for (const { section, items } of groups) {
      let visible = 0;
      for (const { node, text } of items) {
        const matchesAll = terms.every(term => text.includes(term));
        node.hidden = !matchesAll;
        visible += Number(matchesAll);
      }
      section.hidden = visible === 0;
      matches += visible;
    }
    if (status) status.textContent = terms.length ? matches + (matches === 1 ? " match" : " matches") : "";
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
