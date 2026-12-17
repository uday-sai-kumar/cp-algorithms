"""Build the dependency-free reference site from the implementation catalog."""

import argparse
from collections import defaultdict
from html import escape
import json
from pathlib import Path
import re
import sys


ROOT = Path(__file__).resolve().parents[1]
REPO = "https://github.com/uday-sai-kumar/cp-algorithms"
UPSTREAM = "https://cp-algorithms.com"
SLUG = re.compile(r"[a-z0-9]+(?:[-_][a-z0-9]+)*")
ARTICLE = re.compile(r"[A-Za-z0-9_-]+/[A-Za-z0-9_-]+\.md")
SOURCE = re.compile(r"[a-z0-9_]+/[a-z0-9_]+/[a-z0-9_]+\.(?:hpp|py)")
GROUPS = (
    "Algebra", "Data Structures", "Dynamic Programming", "String Processing",
    "Linear Algebra", "Combinatorics", "Numerical Methods", "Geometry", "Graphs",
    "Miscellaneous",
)


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def upstream_catalog():
    data = read_json(ROOT / "catalog/upstream.json")
    if not re.fullmatch(r"[0-9a-f]{40}", data["revision"]):
        raise ValueError("Expected a pinned Git commit for the upstream catalog.")
    entries = {}
    for article in data["articles"]:
        path = article["path"]
        if not ARTICLE.fullmatch(path) or path in entries or article["group"] not in GROUPS:
            raise ValueError(f"Unexpected upstream article entry: {article!r}")
        entries[path] = article
    return data["revision"], entries


def implementations(articles):
    topics = {}
    for path in sorted((ROOT / "catalog").glob("*.json")):
        if path.name == "upstream.json":
            continue
        for topic in read_json(path):
            slug = topic["id"]
            if not SLUG.fullmatch(slug) or slug in topics or topic["group"] not in GROUPS:
                raise ValueError(f"Invalid or duplicate topic: {slug!r}")
            if not topic["upstream"] or set(topic["upstream"]) - articles.keys():
                raise ValueError(f"Unknown upstream article for {slug}: {topic['upstream']}")
            for language, suffix, prefix in (("cpp", ".hpp", "cpp/"), ("python", ".py", "python/")):
                name = topic[language]
                if not SOURCE.fullmatch(name) or not name.startswith(prefix) or not name.endswith(suffix):
                    raise ValueError(f"Invalid {language} path for {slug}: {name}")
                source = (ROOT / name).resolve()
                if not source.is_relative_to(ROOT / language) or not source.is_file():
                    raise ValueError(f"Missing source file for {slug}: {name}")
            topics[slug] = topic
    if not topics:
        raise ValueError("Add at least one paired implementation.")
    return sorted(topics.values(), key=lambda item: (GROUPS.index(item["group"]), item["title"].casefold()))


def group_id(group):
    return group.lower().replace(" ", "-")


def site_page(title, content, prefix="", *, reference=False):
    math = ""
    policy = "default-src 'none'; style-src 'self'; script-src 'self'; base-uri 'none'; form-action 'none'"
    if reference:
        policy += "; img-src 'self' https:"
        policy = policy.replace("style-src 'self'", "style-src 'self' 'unsafe-inline'")
        math = f"""<script src="{prefix}reference/static/math-config.js" defer></script>
<script src="{prefix}reference/static/tex-svg.js" defer></script>"""
    return f"""<!doctype html>
<html lang="en"><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta http-equiv="Content-Security-Policy" content="{policy}">
<meta name="color-scheme" content="light dark">
<title>{escape(title)} · CP Algorithms</title>
<link rel="stylesheet" href="{prefix}style.css">
<script src="{prefix}site.js" defer></script>
{math}
</head><body>
<a class="skip" href="#content">Skip to content</a>
<header class="topbar"><div class="shell bar">
<a class="brand" href="{prefix}index.html">CP Algorithms</a>
<nav aria-label="Main"><a href="{prefix}index.html">Implementations</a>
<a href="{prefix}catalog.html">Topic catalog</a>
<a href="{prefix}guide.html">Language guide</a>
<a href="{REPO}">GitHub</a></nav></div></header>
<main class="shell" id="content">{content}</main>
<footer class="shell footer">
Study reference by Uday Sai Kumar. Topic references credited to
<a href="https://cp-algorithms.com/">CP-Algorithms contributors</a>.
<a href="{prefix}credits.html">Credits and license</a>
</footer>
</body></html>
"""


def search_box(label):
    return f"""<div class="filter" hidden data-filter>
<label for="search">{escape(label)}</label>
<input id="search" type="search" autocomplete="off" placeholder="Search by title or topic">
<output id="result-count" aria-live="polite"></output>
</div>"""


def group_navigation(groups):
    links = "".join(f'<a href="#{group_id(group)}">{escape(group)}</a>' for group in groups)
    return f'<nav class="sections" aria-label="Topics">{links}</nav>'


def implementation_index(topics, articles):
    by_group = defaultdict(list)
    for topic in topics:
        by_group[topic["group"]].append(topic)
    sections = []
    for group, entries in by_group.items():
        cards = []
        for topic in entries:
            title = escape(topic["title"])
            summary = escape(topic["summary"])
            link = f'algorithms/{topic["id"]}.html'
            aliases = " ".join(articles[path]["title"] for path in topic["upstream"])
            cards.append(f"""<li class="card" data-search-item data-keywords="{escape(aliases)}">
<h3><a href="{link}">{title}</a></h3><p>{summary}</p></li>""")
        sections.append(f"""<section id="{group_id(group)}" data-search-group>
<h2>{escape(group)}</h2><ul class="cards">{''.join(cards)}</ul></section>""")
    mapped = len({source for topic in topics for source in topic["upstream"]})
    intro = f"""<div class="intro"><p class="eyebrow">C++23 / Python 3.10+</p>
<h1>Algorithms for competitive programming</h1>
<p>{len(topics)} paired implementations with input contracts, complexity, and editable source code.</p>
<p><a href="catalog.html">Read all {len(articles)} upstream topics</a> or start with the
<a href="guide.html">combined language and OOP guide</a>. {mapped} upstream topics link to a paired implementation.</p></div>"""
    return site_page("Implementations", intro + search_box("Find an implementation")
                     + group_navigation(by_group) + "".join(sections))


def article_url(path):
    return UPSTREAM + "/" + path.removesuffix(".md") + ".html"


def topic_catalog(topics, articles):
    mapped = defaultdict(list)
    by_group = defaultdict(list)
    for topic in topics:
        for source in topic["upstream"]:
            mapped[source].append(topic)
    for source, article in articles.items():
        linked = mapped[source]
        pages = ", ".join(f'<a href="algorithms/{topic["id"]}.html">{escape(topic["title"])}</a>'
                          for topic in linked)
        status = f'Paired implementation · {pages}' if linked else "Original article"
        by_group[article["group"]].append(f"""<li data-search-item>
<div><a href="reference/{source.removesuffix('.md')}.html">{escape(article["title"])}</a>
<span class="subcategory">{escape(article["section"])}</span></div><div>{status}</div></li>""")
    sections = "".join(f"""<section id="{group_id(group)}" data-search-group><h2>{escape(group)}</h2>
<ul class="catalog">{''.join(rows)}</ul></section>""" for group, rows in by_group.items())
    return site_page("Topic catalog", """<div class="intro"><h1>Topic catalog</h1>
<p>Every topic opens the complete attributed upstream article. A paired page gives the C++23 and Python implementations
available in this repository. Some paired pages cover a specific part of a broader article.</p></div>"""
                     + search_box("Find an upstream topic") + group_navigation(by_group) + sections)


def code_panel(topic, language, label):
    path = topic[language]
    source = escape((ROOT / path).read_text(encoding="utf-8"), quote=False)
    return f"""<section class="code-panel" id="{language}">
<div class="code-header"><h2>{label}</h2><a href="{REPO}/blob/main/{path}">View source</a>
<button type="button" data-copy="{language}-code" hidden>Copy code</button></div>
<pre tabindex="0" aria-label="{label} source"><code id="{language}-code">{source}</code></pre></section>"""


def implementation_page(topic, articles):
    group = escape(topic["group"])
    title = escape(topic["title"])
    source_links = "".join(
        f'<li><a href="../reference/{path.removesuffix(".md")}.html">{escape(articles[path]["title"])}</a></li>'
        for path in topic["upstream"])
    content = f"""<div class="intro detail">
<p class="eyebrow"><a href="../index.html#{group_id(group)}">{group}</a></p>
<h1>{title}</h1><p>{escape(topic["summary"])}</p>
<dl><dt>Input and behavior</dt><dd>{escape(topic["contract"])}</dd>
<dt>Complexity</dt><dd>{escape(topic["complexity"])}</dd></dl>
<nav class="sections" aria-label="Source languages"><a href="#cpp">C++23</a><a href="#python">Python</a>
<a href="#reading">Related reading</a></nav></div>
<div class="code-pair">{code_panel(topic, "cpp", "C++23")}{code_panel(topic, "python", "Python")}</div>
<p role="status" id="copy-status"></p>
<section id="reading"><h2>Related reading</h2><ul>{source_links}</ul></section>"""
    return site_page(topic["title"], content, "../")


def guide_files():
    files = {}
    cards = [[], [], []]
    for group, name in enumerate(("fundamentals", "oop", "practice")):
        for lesson in read_json(ROOT / "guide" / f"{name}.json"):
            slug = lesson["id"]
            if not re.fullmatch(r"[a-z0-9]+(?:_[a-z0-9]+)*", slug):
                raise ValueError(f"Invalid guide id: {slug}")
            key = f"guide/{slug}.html"
            if key in files:
                raise ValueError(f"Duplicate guide id: {slug}")
            title = escape(lesson["title"])
            summary = escape(lesson["summary"])
            cards[group].append(f'<li class="card"><h3><a href="{key}">{title}</a></h3><p>{summary}</p></li>')
            notes = "".join(f"<li>{escape(note)}</li>" for note in lesson["notes"])
            sample = ("<h2>Sample input</h2><pre><code>" + escape(lesson["input"]) + "</code></pre>"
                      if lesson.get("input") else "")
            sample += f'<h2>Expected output in both languages</h2><pre><code>{escape(lesson["output"])}</code></pre>'
            sources = {"cpp": f"guide/cpp/{slug}.cpp", "python": f"guide/python/{slug}.py"}
            panels = code_panel(sources, "cpp", "C++23") + code_panel(sources, "python", "Python")
            content = f"""<div class="intro detail"><p class="eyebrow"><a href="../guide.html">Language guide</a></p>
<h1>{title}</h1><p>{summary}</p></div>
<div class="code-pair">{panels}</div><p role="status" id="copy-status"></p>
<section class="prose">{sample}<h2>What to know</h2><ul>{notes}</ul></section>"""
            files[key] = site_page(lesson["title"], content, "../")
    files["guide.html"] = site_page("Language guide", f"""<div class="intro">
<p class="eyebrow">C++23 / Python 3.10+</p><h1>Competitive programming language guide</h1>
<p>Run each example in both languages and compare the results. The guide starts with judge input and core data types,
then covers classes and composition.</p></div>
<section><h2>Contest fundamentals</h2><ul class="cards">{''.join(cards[0])}</ul></section>
<section><h2>Object-oriented programming</h2><ul class="cards">{''.join(cards[1])}</ul></section>
<section><h2>Practice and debugging</h2><ul class="cards">{''.join(cards[2])}</ul></section>""")
    return files


def credits(revision):
    nav = "https://github.com/cp-algorithms/cp-algorithms/blob/" + revision + "/src/navigation.md"
    return site_page("Credits and license", f"""<div class="intro"><h1>Credits and license</h1>
<p>This reference includes original implementations and a language guide in C++23 and Python. The topic catalog adapts the
navigation from <a href="{nav}">CP-Algorithms at {revision[:12]}</a>, organized by its contributors.
That project began as an English translation of material from <a href="https://e-maxx.ru/algo/">e-maxx.ru</a>.</p>
<p>The reference republishes the original articles and their figures, with adapted navigation and links to paired implementations.
The material here is distributed under <a href="https://creativecommons.org/licenses/by-sa/4.0/">
Creative Commons Attribution-ShareAlike 4.0 International</a>.
See the <a href="{REPO}/blob/main/LICENSE">full license</a>. Equations use
<a href="reference/static/MATHJAX-LICENSE.txt">MathJax under Apache 2.0</a>.</p></div>""")


def site_files():
    revision, articles = upstream_catalog()
    topics = implementations(articles)
    files = {
        ".nojekyll": "",
        "index.html": implementation_index(topics, articles),
        "catalog.html": topic_catalog(topics, articles),
        "credits.html": credits(revision),
    }
    for file in ("style.css", "site.js"):
        files[file] = (ROOT / "site" / file).read_text(encoding="utf-8")
    for topic in topics:
        files[f'algorithms/{topic["id"]}.html'] = implementation_page(topic, articles)
    files.update(guide_files())
    return files


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="verify generated pages are current")
    args = parser.parse_args()
    docs = ROOT / "docs"
    files = site_files()
    if args.check:
        actual = {p.relative_to(docs).as_posix() for p in docs.rglob("*")
                  if p.is_file() and p.relative_to(docs).parts[0] != "reference"}
        changes = set(files) ^ actual
        changes.update(name for name in files.keys() & actual
                       if (docs / name).read_text(encoding="utf-8") != files[name])
        if changes:
            sys.exit("Generated site differs. Fix or regenerate: " + ", ".join(sorted(changes)))
        print(f"Verified {len(files)} generated site files.")
        return
    for name, content in files.items():
        path = docs / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8")
    print(f"Built {len(files)} site files in {docs.relative_to(ROOT)}.")


if __name__ == "__main__":
    main()
