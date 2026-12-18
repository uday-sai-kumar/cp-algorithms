"""Build the static reference site from the implementation catalog."""

import argparse
from collections import defaultdict
from functools import cache
from html import escape, unescape
import json
from pathlib import Path
import re
import sys
from urllib.parse import quote

import markdown
from pygments import format as format_tokens
from pygments.formatters import HtmlFormatter
from pygments.lexers import CppLexer, PythonLexer


ROOT = Path(__file__).resolve().parents[1]
REPO = "https://github.com/uday-sai-kumar/cp-algorithms"
UPSTREAM = "https://cp-algorithms.com"
SLUG = re.compile(r"[a-z0-9]+(?:[-_][a-z0-9]+)*")
ARTICLE = re.compile(r"[A-Za-z0-9_-]+/[A-Za-z0-9_-]+\.md")
SOURCE = re.compile(r"[a-z0-9_]+/[a-z0-9_]+/[a-z0-9_]+\.(?:hpp|py)")
LANGUAGES = (("cpp", "C++23"), ("python", "Python"))
VERSIONS = (("iterative", "Iterative"), ("recursive", "Recursive"))
EXAMPLE_MARKER = re.compile(r"\s*(?://|#) docs:(begin|end) ([a-z0-9_-]+)\s*")
GROUPS = (
    "Algebra", "Data Structures", "Dynamic Programming", "String Processing",
    "Linear Algebra", "Combinatorics", "Numerical Methods", "Geometry", "Graphs",
    "Miscellaneous",
)


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


@cache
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
            seen = set()
            for variant in topic.get("variants", ()):
                name = variant["id"]
                if not SLUG.fullmatch(name) or name in seen:
                    raise ValueError(f"Invalid or duplicate variant for {slug}: {name!r}")
                seen.add(name)
                if not set(variant.get("upstream", ())) <= set(topic["upstream"]):
                    raise ValueError(f"Variant {name} for {slug} references an unrelated article")
            topics[slug] = topic
    if not topics:
        raise ValueError("Add at least one paired implementation.")
    return sorted(topics.values(), key=lambda item: (GROUPS.index(item["group"]), item["title"].casefold()))


def group_id(group):
    return group.lower().replace(" ", "-")


GUIDE_GROUPS = (
    ("core_language", "Language foundations"),
    ("fundamentals", "Contest fundamentals"),
    ("collections", "Collections and containers"),
    ("functional", "Iteration and standard algorithms"),
    ("oop", "Object-oriented programming"),
    ("abstraction", "Generics and abstraction"),
    ("systems", "Projects, data, and systems"),
    ("advanced", "Advanced language and runtime"),
    ("practice", "Practice and debugging"),
)
SHEET_PAGES = (
    ("cheatsheets/language", "Language cheat sheet"),
    ("cheatsheets/algorithms", "Algorithms cheat sheet"),
)
SHEET_DOWNLOADS = {
    "cpp23.pdf": "C++23 PDF",
    "python.pdf": "Python PDF",
    "cpp23-python.pdf": "Combined C++23 and Python PDF",
}


@cache
def guide_sections():
    return tuple((title, read_json(ROOT / "guide" / f"{name}.json"))
                 for name, title in GUIDE_GROUPS)


def page_outline(headings):
    if not headings:
        return ""
    base = min(level for _, _, level in headings)
    links = "".join(
        f'<li class="toc-depth-{min(level - base, 3)}">'
        f'<a href="#{quote(anchor, safe="-._~")}">{escape(label)}</a></li>'
        for anchor, label, level in headings)
    return f'<nav class="page-toc" aria-label="On this page"><ul>{links}</ul></nav>'


def nav_link(label, href, *, current=False, nested=""):
    aria = ' aria-current="page"' if current else ""
    return f'<li><a href="{escape(href)}"{aria}>{escape(label)}</a>{nested}</li>'


def nav_branch(label, entries, *, expanded=False):
    state = " open" if expanded else ""
    return f'<li><details{state}><summary>{escape(label)}</summary><ul>{entries}</ul></details></li>'


def reference_href(path):
    return f"reference/{path.removesuffix('.md')}.html"


def paired_anchor(topic):
    return f'paired-{topic["id"]}'


def sidebar(prefix, active_page, active_article, headings, title, implementation):
    _, articles = upstream_catalog()
    outline = page_outline(headings)
    pages = (
        ("home", "Main page", "index.html"),
        ("catalog", "Navigation", "catalog.html"),
        ("implementations", "Implementations", "implementations.html"),
        ("credits", "Credits and license", "credits.html"),
    )
    home = "".join(nav_link(label, prefix + href, current=key == active_page,
                           nested=outline if key == active_page else "")
                   for key, label, href in pages)
    guide = nav_link("Overview", prefix + "guide.html", current=active_page == "guide",
                     nested=outline if active_page == "guide" else "")
    for group, lessons in guide_sections():
        entries = []
        for lesson in lessons:
            key = f'guide/{lesson["id"]}'
            current = key == active_page
            entries.append(nav_link(lesson["title"], prefix + key + ".html",
                                    current=current, nested=outline if current else ""))
        guide += nav_branch(group, "".join(entries),
                            expanded=any(f'guide/{lesson["id"]}' == active_page for lesson in lessons))

    groups = defaultdict(lambda: defaultdict(list))
    for path, article in articles.items():
        current = path == active_article
        nested = outline if current else ""
        if current and implementation:
            item = nav_link(title, prefix + f"algorithms/{implementation}.html",
                            current=True, nested=outline)
            nested = f'<ul class="implementation-link">{item}</ul>'
        groups[article["group"]][article["section"]].append(
            nav_link(article["title"], prefix + reference_href(path),
                     current=current and not implementation, nested=nested))
    active = articles.get(active_article, {})
    sheets = "".join(nav_link(label, prefix + key + ".html", current=active_page == key,
                              nested=outline if active_page == key else "") for key, label in SHEET_PAGES)
    nodes = [nav_branch("Home", home, expanded=active_page in {key for key, _, _ in pages}),
             nav_branch("Cheat sheets", sheets, expanded=active_page.startswith("cheatsheets/")),
             nav_branch("Language guide", guide,
                        expanded=active_page == "guide" or active_page.startswith("guide/"))]
    for group, sections in groups.items():
        children = "".join(
            nav_branch(section, "".join(entries),
                       expanded=group == active.get("group") and section == active.get("section"))
            if section else "".join(entries)
            for section, entries in sections.items())
        nodes.append(nav_branch(group, children, expanded=group == active.get("group")))
    if active_article and active_article not in articles and outline:
        nodes.insert(0, f'<li>{outline}</li>')
    return f"""<aside class="site-sidebar" id="site-sidebar">
<nav class="sidebar-nav" aria-label="Navigation"><ul>{''.join(nodes)}</ul></nav>
</aside>"""


def site_page(title, content, prefix="", *, reference=False, active_page="",
              active_article=None, headings=(), implementation=None):
    math = ""
    sheet = active_page.startswith("cheatsheets/")
    guide_lesson_page = active_page.startswith("guide/")
    layout_class = " guide-layout" if sheet or guide_lesson_page else ""
    if sheet:
        layout_class += " sheet-layout"
        search_target, search_label = active_page + ".html", "Search this cheat sheet"
    elif active_page == "guide" or guide_lesson_page:
        search_target, search_label = "guide.html", "Search the language guide"
    else:
        search_target, search_label = "catalog.html", "Search topics"
    search_placeholder = "Find" if sheet else "Search"
    policy = "default-src 'none'; style-src 'self'; script-src 'self'; font-src 'self'; base-uri 'none'; form-action 'self'"
    if reference:
        policy += "; img-src 'self' https:"
        policy = policy.replace("style-src 'self'", "style-src 'self' 'unsafe-inline'")
        math = f"""<script src="{prefix}reference/static/math-config.js" defer></script>
<script src="{prefix}reference/static/tex-svg.js" defer></script>"""
    return f"""<!doctype html>
<html lang="en" data-theme="light"><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta http-equiv="Content-Security-Policy" content="{policy}">
<meta name="color-scheme" content="light dark">
<title>{escape(title)} - Algorithms for Competitive Programming</title>
<link rel="stylesheet" href="{prefix}style.css">
<script src="{prefix}site.js" defer></script>
{math}
</head><body>
<a class="skip" href="#content">Skip to content</a>
<header class="topbar"><div class="shell bar">
<button class="menu-toggle" type="button" data-menu-toggle aria-controls="site-sidebar"
 aria-label="Open navigation" aria-expanded="false"><span aria-hidden="true">☰</span></button>
<a class="brand" href="{prefix}index.html"><span class="brand-mark" aria-hidden="true">CP</span>
<span>Algorithms for Competitive Programming</span></a>
<button class="theme-toggle" type="button" data-theme-toggle aria-label="Dark theme" aria-pressed="false">
<span aria-hidden="true">☾</span></button>
<form class="global-search" action="{prefix}{search_target}" method="get" data-global-search role="search">
<label class="visually-hidden" for="global-search">{search_label}</label>
<span class="search-symbol" aria-hidden="true"></span>
<input id="global-search" name="q" type="search" autocomplete="off" placeholder="{search_placeholder}">
</form>
<a class="repository" href="{REPO}">uday-sai-kumar/cp-algorithms</a>
</div></header>
<button class="sidebar-backdrop" data-sidebar-close type="button" aria-label="Close navigation" tabindex="-1"></button>
<div class="shell doc-layout{layout_class}">
{sidebar(prefix, active_page, active_article, headings, title, implementation)}
<main class="site-main" id="content">{content}</main>
</div>
<footer class="shell footer">
Study reference by Uday Sai Kumar. Topic references credited to
<a href="https://cp-algorithms.com/">CP-Algorithms contributors</a>.
<a href="{prefix}credits.html">Credits and license</a>
</footer>
</body></html>
"""


def search_box(label, placeholder="Search by title or topic"):
    return f"""<div class="filter" hidden data-filter>
<label for="search">{escape(label)}</label>
<input id="search" type="search" autocomplete="off" placeholder="{escape(placeholder)}">
<output id="result-count" aria-live="polite"></output>
</div>"""


def group_outline(groups):
    return [(group_id(group), group, 2) for group in groups]


def home_page(topics, articles, prefix=""):
    content = f"""<div class="intro">
<h1>Algorithms for Competitive Programming</h1>
<p>A competitive programming reference with {len(articles)} CP-Algorithms topics
and {len(topics)} paired C++23 and Python implementations available within the articles.</p>
<ul class="plain-list">
<li><a href="{prefix}catalog.html">Navigation</a> <span>Browse topics in the CP-Algorithms order.</span></li>
<li><a href="{prefix}implementations.html">Implementations</a> <span>Read the code, input contracts, and complexity.</span></li>
<li><a href="{prefix}guide.html">Language guide</a> <span>Learn C++23 and Python from the first program through advanced topics.</span></li>
<li><a href="{prefix}cheatsheets/language.html">Language cheat sheet</a> <span>Look up C++23 and Python syntax and library operations.</span></li>
<li><a href="{prefix}cheatsheets/algorithms.html">Algorithms cheat sheet</a> <span>Find a contest template, its complexity, and the full implementation.</span></li>
</ul>
</div>"""
    return site_page("Main page", content, prefix, active_page="home")


def implementation_index(topics, articles):
    by_group = defaultdict(list)
    for topic in topics:
        by_group[topic["group"]].append(topic)
    sections = []
    for group, entries in by_group.items():
        entries_html = []
        for topic in entries:
            title = escape(topic["title"])
            summary = escape(topic["summary"])
            link = f'{reference_href(topic["upstream"][0])}#{paired_anchor(topic)}'
            aliases = " ".join(articles[path]["title"] for path in topic["upstream"])
            entries_html.append(f"""<li data-search-item data-keywords="{escape(aliases)}">
<a href="{link}">{title}</a> <span>{summary}</span></li>""")
        sections.append(f"""<section id="{group_id(group)}" data-search-group>
<h2>{escape(group)}</h2><ul class="plain-list">{''.join(entries_html)}</ul></section>""")
    intro = f"""<div class="intro"><h1>Implementations</h1>
<p>{len(topics)} paired C++23 and Python examples with input contracts and complexity.</p>
<p><a href="cheatsheets/algorithms.html">Open the algorithms cheat sheet</a></p></div>"""
    return site_page("Implementations", intro + search_box("Find an implementation")
                     + "".join(sections), active_page="implementations",
                     headings=group_outline(by_group))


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
        pages = ", ".join(f'<a href="{reference_href(source)}#{paired_anchor(topic)}">{escape(topic["title"])}</a>'
                          for topic in linked)
        status = pages if linked else ""
        by_group[article["group"]].append(f"""<li data-search-item>
<div><a href="reference/{source.removesuffix('.md')}.html">{escape(article["title"])}</a>
<span class="subcategory">{escape(article["section"])}</span></div><div>{status}</div></li>""")
    sections = "".join(f"""<section id="{group_id(group)}" data-search-group><h2>{escape(group)}</h2>
<ul class="catalog">{''.join(rows)}</ul></section>""" for group, rows in by_group.items())
    return site_page("Navigation", """<div class="intro"><h1>Navigation</h1>
<p>Open an article or jump directly to its C++23 and Python implementation.</p>
<p><a href="cheatsheets/algorithms.html">Open the algorithms cheat sheet</a></p></div>"""
                     + search_box("Find a topic") + sections, active_page="catalog",
                     headings=group_outline(by_group))


def highlight_source(source, language):
    lexer = CppLexer() if language == "cpp" else PythonLexer()
    # Skip lexer preprocessing so the Copy code button keeps the original whitespace.
    tokens = ((kind, value) for _, kind, value in lexer.get_tokens_unprocessed(source))
    html = format_tokens(tokens, HtmlFormatter(nowrap=True))
    return html if source.endswith("\n") else html.removesuffix("\n")


@cache
def read_source(path):
    return (ROOT / path).read_text(encoding="utf-8")


@cache
def source_examples(path):
    lines = read_source(path).splitlines(keepends=True)
    examples = {}
    pending = None
    for number, line in enumerate(lines, 1):
        match = EXAMPLE_MARKER.fullmatch(line)
        if not match:
            continue
        action, key = match.groups()
        if action == "begin" and pending is None and key not in examples:
            pending = key, number + 1
        elif action == "end" and pending is not None and pending[0] == key:
            start = pending[1]
            if start == number:
                raise ValueError(f"Empty example {key} in {path}:{number}")
            examples[key] = "".join(lines[start - 1:number - 1]), start, number - 1
            pending = None
        else:
            raise ValueError(f"Unmatched or duplicate example marker in {path}:{number}")
    if pending is not None:
        raise ValueError(f"Unclosed example {pending[0]} in {path}")
    return examples


def code_panel(path, language, label, panel_id, heading_level, *, example=None):
    source_link = f"{REPO}/blob/main/{path}"
    if example is None:
        text = read_source(path)
    else:
        examples = source_examples(path)
        if example not in examples:
            raise ValueError(f"Missing example {example} in {path}")
        text, start, end = examples[example]
        source_link += f"#L{start}-L{end}"
    source = highlight_source(text, language)
    panel_id = escape(panel_id)
    label = escape(label)
    heading = f"h{heading_level}"
    return f"""<section class="code-panel">
<div class="code-header"><{heading}>{label}</{heading}><a href="{source_link}">View source</a>
<button type="button" data-copy="{panel_id}-code" hidden>Copy code</button></div>
<pre class="highlight" tabindex="0" aria-label="{label} source"><code id="{panel_id}-code">{source}</code></pre></section>"""


def language_examples(path, language, name, panel_id, heading_level, variants):
    full_source = code_panel(path, language, name, panel_id, heading_level)
    if not variants:
        return full_source
    groups = []
    for variant in variants:
        key = variant["id"]
        title = escape(variant["title"])
        note = f'<p>{escape(variant["note"])}</p>' if variant.get("note") else ""
        panels = []
        for version, version_label in VERSIONS:
            example = f"{key}-{version}"
            panels.append(code_panel(path, language, version_label, f"{panel_id}-{example}",
                                     heading_level + 1, example=example))
        groups.append(f'<section class="code-versions"><h{heading_level}>{title}</h{heading_level}>'
                      f'{note}{"".join(panels)}</section>')
    return ("".join(groups) + '<details class="code-source"><summary>Complete source</summary>'
            + full_source + "</details>")


def code_tab_button(panel_id, name):
    return f'<button type="button" role="tab" id="{panel_id}-tab" aria-controls="{panel_id}">{name}</button>'


def code_tab_group(label, tabs, panes, *, compare):
    compare_attr = " data-code-compare" if compare else ""
    return (f'<div class="code-tabs" data-code-tabs{compare_attr}><div class="code-tab-list" role="tablist" '
            f'aria-label="{escape(label)} languages" hidden>{"".join(tabs)}</div>{"".join(panes)}</div>')


def with_dry_run(source, steps, panel_id, heading_level, language_label):
    if steps is None:
        return source
    target = f"{panel_id}-dry-run"
    heading = f"h{heading_level}"
    return (f'<a class="code-dry-run-link" href="#{target}" '
            f'aria-label="Jump to the {language_label} dry run">Jump to dry run</a>'
            f'{source}<section class="code-dry-run prose" id="{target}" tabindex="-1" '
            f'aria-labelledby="{target}-title">'
            f'<{heading} id="{target}-title">{language_label} step-by-step dry run</{heading}>'
            f'{steps}</section>')


def code_tabs(topic, *, anchor="", heading_level=2, article=None, compare=False, dry_runs=None):
    variants = topic.get("variants", ())
    if article is not None:
        variants = [item for item in variants if "upstream" not in item or article in item["upstream"]]
    dry_runs = dry_runs or {}
    tabs = []
    panes = []
    for language, name in LANGUAGES:
        panel_id = f"{anchor}-{language}" if anchor else language
        tabs.append(code_tab_button(panel_id, name))
        source = language_examples(topic[language], language, name, panel_id, heading_level, variants)
        source = with_dry_run(source, dry_runs.get(language), panel_id, heading_level, name)
        panes.append(f'<div class="code-language" id="{panel_id}">{source}</div>')
    if compare:
        panel_id = f"{anchor}-compare" if anchor else "compare"
        tabs.append(code_tab_button(panel_id, "Compare"))
        columns = []
        example_level = heading_level + 1 if variants else heading_level
        for language, name in LANGUAGES:
            heading = f"<h{heading_level}>{name}</h{heading_level}>" if variants else ""
            column_id = f"{panel_id}-{language}"
            source = language_examples(topic[language], language, name, column_id, example_level, variants)
            source = with_dry_run(source, dry_runs.get(language), column_id, example_level, name)
            columns.append(f'<div class="compare-column">{heading}{source}</div>')
        panes.append(f'<div class="code-language" id="{panel_id}" hidden>'
                     f'<div class="code-comparison">{"".join(columns)}</div></div>')
    return code_tab_group(topic["title"], tabs, panes, compare=compare)


def implementation_page(topic, articles):
    group = escape(topic["group"])
    title = escape(topic["title"])
    source_links = "".join(
        f'<li><a href="../reference/{path.removesuffix(".md")}.html">{escape(articles[path]["title"])}</a></li>'
        for path in topic["upstream"])
    content = f"""<div class="intro detail">
<p class="eyebrow"><a href="../implementations.html#{group_id(group)}">{group}</a></p>
<h1>{title}</h1><p>{escape(topic["summary"])}</p>
<dl><dt>Input and behavior</dt><dd>{escape(topic["contract"])}</dd>
<dt>Complexity</dt><dd>{escape(topic["complexity"])}</dd></dl>
<nav class="sections" aria-label="Source languages"><a href="#cpp">C++23</a><a href="#python">Python</a>
<a href="#reading">Related reading</a></nav></div>
{code_tabs(topic)}
<p role="status" id="copy-status"></p>
<section id="reading"><h2>Related reading</h2><ul>{source_links}</ul></section>"""
    return site_page(topic["title"], content, "../", active_article=topic["upstream"][0],
                     implementation=topic["id"],
                     headings=[("cpp", "C++23", 2), ("python", "Python", 2),
                               ("reading", "Related reading", 2)])


def lesson_outline(tokens):
    for token in tokens:
        yield token["id"], unescape(token["name"]), token["level"]
        yield from lesson_outline(token["children"])


def guide_sources(lesson):
    slug = lesson["id"]
    return {"cpp": lesson.get("cpp", f"guide/cpp/{slug}.cpp"),
            "python": lesson.get("python", f"guide/python/{slug}.py")}


def guide_dry_runs(lesson):
    path = ROOT / "guide/dry_runs" / f'{lesson["id"]}.md'
    cpp, marker, python = path.read_text(encoding="utf-8").partition("\n<!-- python -->\n")
    if not marker or "<!-- python -->" in python:
        raise ValueError(f"Expected one Python dry-run marker in {path}")
    runs = {}
    for language, text in (("cpp", cpp), ("python", python)):
        steps = markdown.markdown(text.strip())
        if not steps.startswith("<ol>") or not steps.endswith("</ol>"):
            raise ValueError(f"Expected an ordered {language} dry run in {path}")
        runs[language] = steps
    return runs


def guide_example(lesson):
    sources = dict(lesson, **guide_sources(lesson))
    sample_input = ""
    if "input" in lesson:
        sample_input = (f'<div class="prose"><h3 id="sample-input">Sample input</h3>'
                        f'<pre><code>{escape(lesson["input"])}</code></pre></div>')
    sample_output = f'<h3 id="output">Expected output</h3><pre><code>{escape(lesson["output"])}</code></pre>'
    tabs = code_tabs(sources, heading_level=3, compare=True, dry_runs=guide_dry_runs(lesson))
    return (f'<div class="guide-example">{sample_input}{tabs}'
            f'<p role="status" id="copy-status"></p><div class="prose">{sample_output}</div></div>')


def guide_lesson(lesson):
    source = ROOT / "guide/lessons" / f'{lesson["id"]}.md'
    text = source.read_text(encoding="utf-8").strip()
    marker = "<!-- example -->"
    if text.splitlines().count(marker) > 1:
        raise ValueError(f"Duplicate example marker in {source}")
    if marker not in text.splitlines():
        text += f"\n\n{marker}"
    text = text.replace(marker, f"## Runnable example {{#example}}\n\n{marker}", 1)
    engine = markdown.Markdown(extensions=["markdown.extensions.tables", "markdown.extensions.toc",
                                           "markdown.extensions.attr_list", "pymdownx.superfences",
                                           "pymdownx.highlight"])
    body = engine.convert(text)
    if marker not in body:
        raise ValueError(f"Place the example marker on its own line outside a code block in {source}")
    headings = list(lesson_outline(engine.toc_tokens))
    return body.replace(marker, guide_example(lesson), 1), headings


def guide_navigation(ordered, index):
    links = []
    for offset, relation, label in ((-1, "prev", "Previous chapter"), (1, "next", "Next chapter")):
        neighbor = index + offset
        if 0 <= neighbor < len(ordered):
            lesson = ordered[neighbor]
            links.append(f'<a rel="{relation}" href="{lesson["id"]}.html"><span>{label}</span>'
                         f'{escape(lesson["title"])}</a>')
    return f'<nav class="guide-nav" aria-label="Chapter navigation">{"".join(links)}</nav>'


def guide_files():
    files = {}
    sections = []
    ordered = [lesson for _, lessons in guide_sections() for lesson in lessons]
    for group, lessons in guide_sections():
        section_id = group_id(group)
        entries = []
        for lesson in lessons:
            slug = lesson["id"]
            if not re.fullmatch(r"[a-z0-9]+(?:_[a-z0-9]+)*", slug):
                raise ValueError(f"Invalid guide id: {slug}")
            key = f"guide/{slug}.html"
            if key in files:
                raise ValueError(f"Duplicate guide id: {slug}")
            title = escape(lesson["title"])
            summary = escape(lesson["summary"])
            body, headings = guide_lesson(lesson)
            keywords = escape(" ".join([group, *lesson.get("keywords", ()), *(h[1] for h in headings)]))
            entries.append(f'<li data-search-item data-keywords="{keywords}"><a href="{key}">{title}</a> '
                           f'<span>{summary}</span></li>')
            notes = "".join(f"<li>{escape(note)}</li>" for note in lesson.get("notes", ()))
            if notes:
                body += f'<h2 id="notes">What to remember</h2><ul>{notes}</ul>'
                headings.append(("notes", "What to remember", 2))
            content = f"""<div class="intro detail"><p class="eyebrow"><a href="../guide.html#{section_id}">{escape(group)}</a></p>
<h1>{title}</h1><p>{summary}</p></div>
<article class="lesson-body">{body}</article>
{guide_navigation(ordered, len(files))}"""
            files[key] = site_page(lesson["title"], content, "../", active_page=key.removesuffix(".html"),
                                   headings=headings)
        sections.append(f'<section id="{section_id}" data-search-group><h2>{escape(group)}</h2>'
                        f'<ul class="plain-list">{"".join(entries)}</ul></section>')
    intro = f"""<div class="intro"><h1>C++23 and Python language guide</h1>
<p>Study both languages from your first program through generic programming, standard libraries, and concurrency.</p>
<p><a href="guide/{ordered[0]['id']}.html">Start with {escape(ordered[0]['title'])}</a> or use the <a href="cheatsheets/language.html">language cheat sheet</a> for a quick lookup.
Each example has a step-by-step dry run. Use Compare to read both languages together.</p></div>"""
    files["guide.html"] = site_page("Language guide", intro + search_box("Find a chapter") + "".join(sections),
                                   active_page="guide",
                                   headings=group_outline(group for group, _ in guide_sections()))
    return files


def validate_sheet(sections, links, link_key):
    ids = set()
    for section in sections:
        if not section["cards"]:
            raise ValueError(f'Empty cheat sheet section {section["id"]}')
        for item in (section, *section["cards"]):
            slug = item["id"]
            if not re.fullmatch(r"[a-z0-9]+(?:-[a-z0-9]+)*", slug) or slug in ids:
                raise ValueError(f"Invalid or duplicate cheat sheet id {slug!r}")
            ids.add(slug)
        for card in section["cards"]:
            if card[link_key] not in links:
                raise ValueError(f'Unknown cheat sheet reference {card[link_key]!r} in {card["id"]}')
            versions = card.get("versions")
            if versions is not None and versions.keys() != {version for version, _ in VERSIONS}:
                raise ValueError(f'Expected iterative and recursive versions in {card["id"]}')
            snippets = versions.values() if versions is not None else (card,)
            for snippet in snippets:
                for language, _ in LANGUAGES:
                    if not snippet[language].strip() or not snippet[language].endswith("\n"):
                        raise ValueError(f'Expected a {language} snippet with a final newline in {card["id"]}')


def sheet_snippet(source, language, name, title, code_id):
    label = f"{name} for {title}"
    highlighted = highlight_source(source, language)
    return f"""<div class="sheet-snippet sheet-snippet-{language}">
<div class="sheet-snippet-bar"><span>{name}</span><button type="button" data-copy="{code_id}"
 aria-label="Copy {label}" hidden>Copy</button></div>
<pre class="highlight" tabindex="0" aria-label="{label}"><code id="{code_id}">{highlighted}</code></pre></div>"""


def sheet_card(card, section, view, link, link_label):
    slug = card["id"]
    title = escape(card["title"])
    versions = card.get("versions")
    columns = []
    for language, name in LANGUAGES:
        if view != "compare" and view != language:
            continue
        identifier = f"sheet-{slug}-{view}-{language}"
        if versions is None:
            columns.append(sheet_snippet(card[language], language, name, title, f"{identifier}-code"))
        else:
            blocks = []
            for version, label in VERSIONS:
                suffix = "code" if version == "iterative" else "recursive-code"
                blocks.append(sheet_snippet(versions[version][language], language, f"{name} · {label}",
                                            title, f"{identifier}-{suffix}"))
            columns.append(f'<div class="sheet-versions" role="group" aria-label="{name} versions">'
                           f'{"".join(blocks)}</div>')
    costs = ""
    if "time" in card:
        costs = (f'<dl class="sheet-costs"><div><dt>Time</dt><dd>{escape(card["time"])}</dd></div>'
                 f'<div><dt>Space</dt><dd>{escape(card["space"])}</dd></div></dl>')
    snippets = versions.values() if versions is not None else (card,)
    code = " ".join(snippet[language] for snippet in snippets for language, _ in LANGUAGES)
    search = " ".join([section, code, *card.get("keywords", ())])
    keywords = escape(" ".join(search.split()))
    return f"""<article class="sheet-card" id="sheet-{slug}-{view}" data-search-item
 data-search-key="{slug}" data-keywords="{keywords}">
<div class="sheet-card-head"><div><h4>{title}</h4><p>{escape(card["purpose"])}</p></div>
<a href="{escape(link)}" aria-label="{link_label} for {title}">{link_label}</a></div>
{costs}<div class="sheet-snippets">{"".join(columns)}</div>
<p class="sheet-note">{escape(card["note"])}</p></article>"""


def sheet_tabs(sections, title, links, link_key, link_label):
    tabs = []
    panes = []
    for view, name in (*LANGUAGES, ("compare", "Compare")):
        panel_id = f"cheatsheet-{view}"
        tabs.append(code_tab_button(panel_id, name))
        jumps = []
        groups = []
        for section in sections:
            section_id = f'sheet-{section["id"]}-{view}'
            label = escape(section["title"])
            jumps.append(f'<a href="#{section_id}">{label}</a>')
            cards = "".join(sheet_card(card, section["title"], view, links[card[link_key]], link_label)
                            for card in section["cards"])
            groups.append(f'<section class="sheet-group" data-search-group id="{section_id}">'
                          f'<h3>{label}</h3><div class="sheet-cards">{cards}</div></section>')
        hidden = " hidden" if view == "compare" else ""
        panes.append(f'<div class="code-language sheet-pane" id="{panel_id}"{hidden}>'
                     f'<nav class="sheet-jumps" aria-label="{name} topics">{"".join(jumps)}</nav>'
                     f'{"".join(groups)}</div>')
    return code_tab_group(title, tabs, panes, compare=True)


def sheet_chooser(links):
    choices = (
        ("Static range sums", "Prefix sums", "O(n) build, O(1) query", "../guide/ranges.html"),
        ("Point updates and range sums", "Fenwick tree", "O(log n) per update or query", links["fenwick"]),
        ("General associative range query with updates", "Segment tree", "O(log n) per point update or query", links["segment_tree"]),
        ("Unweighted shortest paths", "BFS", "O(V + E)", links["graph-bfs"]),
        ("Weights are 0 or 1", "0–1 BFS", "O(V + E)", links["graph-zero-one-bfs"]),
        ("Nonnegative weighted shortest paths", "Dijkstra with a heap", "O(V + E log(E + 1)) with a lazy heap", links["graph-dijkstra"]),
        ("Negative edges and one source", "Bellman–Ford", "O(VE), detects reachable negative cycles", links["graph-bellman-ford"]),
        ("All pairs on a small graph", "Floyd–Warshall", "O(V³) time, O(V²) space", links["graph-floyd-warshall"]),
        ("Minimum threshold for a monotone predicate", "Binary search on the answer", "O(log R) predicate calls over R candidates", links["search"]),
        ("Overlapping subproblems with a bounded state", "Dynamic programming", "States × transitions per state", links["knapsack"]),
    )
    rows = "".join(f'<tr><th scope="row">{signal}</th><td><a href="{href}">{name}</a></td><td>{cost}</td></tr>'
                   for signal, name, cost, href in choices)
    return f"""<section class="sheet-chooser" id="choose-algorithm"><h2>Choose an approach</h2>
<div class="sheet-table"><table><thead><tr><th scope="col">Problem signal</th><th scope="col">Start with</th>
<th scope="col">Cost</th></tr></thead><tbody>{rows}</tbody></table></div></section>"""


def sheet_algorithm_index(topics, articles, links):
    groups = defaultdict(list)
    for topic in topics:
        groups[topic["group"]].append(topic)
    sections = []
    for group, entries in groups.items():
        items = []
        for topic in entries:
            keywords = escape(" ".join(articles[path]["title"] for path in topic["upstream"]))
            items.append(f"""<li data-search-item data-keywords="{keywords}">
<a href="{links[topic['id']]}">{escape(topic['title'])}</a>
<p>{escape(topic['summary'])}</p><span>{escape(topic['complexity'])}</span></li>""")
        sections.append(f'<section class="sheet-index-group" data-search-group><h3>{escape(group)}</h3>'
                        f'<ul>{"".join(items)}</ul></section>')
    return (f'<section class="sheet-index" id="algorithm-index"><h2>Algorithm index</h2>'
            f'<p>{len(topics)} local implementations with complexity and input assumptions.</p>{"".join(sections)}</section>')


def cheat_sheet_files(topics, articles):
    lesson_links = {lesson["id"]: f'../guide/{lesson["id"]}.html'
                    for _, lessons in guide_sections() for lesson in lessons}
    algorithm_links = {topic["id"]: f'../{reference_href(topic["upstream"][0])}#{paired_anchor(topic)}'
                       for topic in topics}
    language_sections = read_json(ROOT / "sheets/language.json")
    algorithm_sections = (read_json(ROOT / "sheets/algorithms-structures.json")
                          + read_json(ROOT / "sheets/algorithms-toolkit.json"))
    opening = {"toolkit-techniques": 0, "toolkit-array-grid": 1, "ds-range-connectivity": 2}
    algorithm_sections.sort(key=lambda section: opening.get(section["id"], 3))
    validate_sheet(language_sections, lesson_links, "lesson")
    validate_sheet(algorithm_sections, algorithm_links, "topic")
    downloads = "\n".join(f'<a href="{filename}" download>{label}</a>'
                          for filename, label in SHEET_DOWNLOADS.items())
    files = {}
    for (page, title), sections in zip(SHEET_PAGES, (language_sections, algorithm_sections), strict=True):
        algorithms = page.endswith("/algorithms")
        headings = [("quick-reference", "Quick reference", 2)]
        if algorithms:
            summary = "Pick a method from the constraints, then copy a template or check its full implementation."
            intro = sheet_chooser(algorithm_links)
            reference = sheet_tabs(sections, title, algorithm_links, "topic", "Read topic")
            index = sheet_algorithm_index(topics, articles, algorithm_links)
            headings.insert(0, ("choose-algorithm", "Choose an approach", 2))
            headings.append(("algorithm-index", "Algorithm index", 2))
            shortcut = '<a href="#quick-reference">Templates</a><a href="#algorithm-index">Algorithm index</a>'
            placeholder = "Try BFS, knapsack, or sieve"
        else:
            summary = "Find the syntax, container, or library operation you need in C++23 and Python."
            intro = index = ""
            reference = sheet_tabs(sections, title, lesson_links, "lesson", "Full lesson")
            shortcut = '<a href="../guide.html">Language guide</a>'
            placeholder = "Try Counter, lambda, or sorting"
        nav = "".join(nav_link(name, key.rsplit("/", 1)[-1] + ".html", current=key == page)
                      for (key, _), name in zip(SHEET_PAGES, ("Language", "Algorithms"), strict=True))
        filters = search_box("Find a topic", placeholder)
        body = f"""<div class="sheet-hero">
<p class="sheet-kicker">C++23 / PYTHON 3.10+</p><h1>{title}</h1><p>{summary}</p>
<nav aria-label="Cheat sheets"><ul>{nav}</ul></nav>
<div class="sheet-actions">{shortcut}{downloads}
<button type="button" data-print-sheet hidden>Print page</button></div>
</div>
<div class="sheet-filter">{filters}</div>{intro}
<section id="quick-reference"><h2>Quick reference</h2>{reference}</section>{index}
<p role="status" id="copy-status" class="sheet-copy-status"></p>"""
        files[page + ".html"] = site_page(title, body, "../", active_page=page, headings=headings)
    return files


def credits(revision):
    nav = "https://github.com/cp-algorithms/cp-algorithms/blob/" + revision + "/src/navigation.md"
    return site_page("Credits and license", f"""<div class="intro"><h1>Credits and license</h1>
<p>This reference includes original implementations and a language guide in C++23 and Python. The topic catalog adapts the
navigation from <a href="{nav}">CP-Algorithms at {revision[:12]}</a>, organized by its contributors.
That project began as an English translation of material from <a href="https://e-maxx.ru/algo/">e-maxx.ru</a>.</p>
<p>The reference republishes the original articles and their figures, with adapted navigation and paired implementations within each article.
The material here is distributed under <a href="https://creativecommons.org/licenses/by-sa/4.0/">
Creative Commons Attribution-ShareAlike 4.0 International</a>.
See the <a href="{REPO}/blob/main/LICENSE">full license</a>. Equations use
<a href="reference/static/MATHJAX-LICENSE.txt">MathJax under Apache 2.0</a>.</p>
<p>The documentation layout follows <a href="https://cp-algorithms.com/">CP-Algorithms</a>.
<a href="fonts/inter-OFL.txt">Inter</a> and <a href="fonts/jetbrains-mono-OFL.txt">JetBrains Mono</a>
are distributed under the SIL Open Font License.</p></div>""",
                     active_page="credits")


def site_files():
    revision, articles = upstream_catalog()
    topics = implementations(articles)
    files = {
        ".nojekyll": "",
        "index.html": home_page(topics, articles),
        "implementations.html": implementation_index(topics, articles),
        "catalog.html": topic_catalog(topics, articles),
        "credits.html": credits(revision),
    }
    for file in ("style.css", "site.js"):
        files[file] = (ROOT / "site" / file).read_text(encoding="utf-8")
    for topic in topics:
        files[f'algorithms/{topic["id"]}.html'] = implementation_page(topic, articles)
    files.update(guide_files())
    files.update(cheat_sheet_files(topics, articles))
    rendered = {name: content.encode("utf-8") for name, content in files.items()}
    for name in ("inter-latin.woff2", "jetbrains-mono-latin.woff2", "inter-OFL.txt", "jetbrains-mono-OFL.txt"):
        relative = f"fonts/{name}"
        rendered[relative] = (ROOT / "site" / relative).read_bytes()
    return rendered


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="verify generated pages are current")
    args = parser.parse_args()
    docs = ROOT / "docs"
    files = site_files()
    _, articles = upstream_catalog()
    root_files = {
        ".nojekyll": b"",
        "index.html": home_page(implementations(articles), articles, "docs/").encode("utf-8"),
    }
    if args.check:
        actual = {p.relative_to(docs).as_posix() for p in docs.rglob("*")
                  if p.is_file() and p.relative_to(docs).parts[0] != "reference"}
        # PDF downloads are published separately from the generated HTML.
        actual.difference_update(f"cheatsheets/{filename}" for filename in SHEET_DOWNLOADS)
        changes = set(files) ^ actual
        changes.update(name for name in files.keys() & actual
                       if (docs / name).read_bytes() != files[name])
        changes.update(f"../{name}" for name, data in root_files.items()
                       if not (ROOT / name).is_file() or (ROOT / name).read_bytes() != data)
        if changes:
            sys.exit("Generated site differs. Fix or regenerate: " + ", ".join(sorted(changes)))
        print(f"Verified {len(files)} generated site files and the repository-root entry point.")
        return
    for name, content in files.items():
        path = docs / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
    for name, data in root_files.items():
        (ROOT / name).write_bytes(data)
    print(f"Built {len(files)} site files in {docs.relative_to(ROOT)} and the repository-root entry point.")


if __name__ == "__main__":
    main()
