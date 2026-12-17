"use strict";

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

  input.addEventListener("input", () => {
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
    status.textContent = terms.length ? matches + (matches === 1 ? " match" : " matches") : "";
  });
  filter.hidden = false;
}

if (navigator.clipboard) {
  const status = document.querySelector("#copy-status");
  for (const button of document.querySelectorAll("[data-copy]")) {
    const code = document.getElementById(button.dataset.copy);
    button.hidden = false;
    button.addEventListener("click", async () => {
      try {
        await navigator.clipboard.writeText(code.textContent);
        status.textContent = "Code copied.";
      } catch {
        status.textContent = "Select the code to copy it manually.";
      }
    });
  }
}
