"""Render the pinned, attributed CP-Algorithms articles for GitHub Pages."""

import argparse
from collections import defaultdict
from html import escape
from html.parser import HTMLParser
from pathlib import PurePosixPath
import posixpath
import re
import sys
from urllib.parse import quote, unquote, urlsplit, urlunsplit

import markdown

from build_site import ROOT, UPSTREAM, article_url, implementations, site_page, upstream_catalog


SOURCE = ROOT / "upstream"
PAGES = ROOT / "docs/reference"
ASSET_SUFFIXES = {".gif", ".jpeg", ".jpg", ".png", ".svg", ".tex", ".webp"}
BLOCKED = {"script", "iframe", "object", "embed", "style", "svg", "form", "template"}
ALLOWED = set("""a abbr b blockquote br caption center cite code dd del details div dl dt em
h1 h2 h3 h4 h5 h6 hr i img kbd label li ol p pre samp small span strong sub
summary sup table tbody td th thead tfoot tr ul var""".split())
VOID = {"br", "hr", "img"}
ATTRIBUTES = {"alt", "class", "colspan", "height", "id", "open", "rowspan", "start", "title", "width"}
EXTENSIONS = [
    "markdown.extensions.meta", "markdown.extensions.toc", "markdown.extensions.tables",
    "markdown.extensions.attr_list", "markdown.extensions.admonition", "pymdownx.arithmatex",
    "pymdownx.details", "pymdownx.tabbed", "pymdownx.superfences", "pymdownx.highlight",
]


class ArticleMarkup(HTMLParser):
    def __init__(self, source, local):
        super().__init__(convert_charrefs=False)
        self.source = source
        self.local = local
        self.result = []
        self.suppressed = []

    def url(self, value):
        if not value or any(ord(char) < 32 for char in value):
            return None
        try:
            parts = urlsplit(value)
        except ValueError:
            return None
        if parts.scheme:
            if parts.scheme not in ("http", "https", "mailto"):
                return None
            if parts.hostname != "cp-algorithms.com":
                return value
        if parts.netloc and not parts.scheme:
            return None
        if not parts.path:
            return value
        path = unquote(parts.path)
        if path.startswith("/"):
            path = path.lstrip("/")
        else:
            path = posixpath.normpath(posixpath.join(posixpath.dirname(self.source), path))
        html = path.removesuffix(".md") + ".html" if path.endswith(".md") else path
        if html in self.local:
            relative = posixpath.relpath(html, posixpath.dirname(self.source))
            return urlunsplit(("", "", quote(relative, safe="/.-_"), parts.query, parts.fragment))
        if path in ("navigation.md", "navigation.html"):
            return "../../catalog.html"
        if parts.scheme:
            return value
        # The upstream site still serves editorial pages and media external to this snapshot.
        if path.startswith("../"):
            return None
        return urlunsplit(("https", "cp-algorithms.com", "/" + quote(html, safe="/.-_"),
                           parts.query, parts.fragment))

    def handle_starttag(self, tag, attrs):
        if tag in BLOCKED:
            if tag != "embed":
                self.suppressed.append(tag)
            return
        if self.suppressed or tag not in ALLOWED:
            return
        rendered = []
        for name, value in attrs:
            if (tag, name) in (("a", "href"), ("img", "src")):
                value = self.url(value)
            elif name not in ATTRIBUTES:
                continue
            if name == "open" and tag == "details":
                rendered.append(" open")
            elif value is not None:
                rendered.append(f' {name}="{escape(value)}"')
        self.result.append(f"<{tag}{''.join(rendered)}>")

    def handle_startendtag(self, tag, attrs):
        self.handle_starttag(tag, attrs)
        if tag not in VOID:
            self.handle_endtag(tag)

    def handle_endtag(self, tag):
        if self.suppressed:
            if self.suppressed[-1] == tag:
                self.suppressed.pop()
            return
        if tag in ALLOWED and tag not in VOID:
            self.result.append(f"</{tag}>")

    def handle_data(self, data):
        if not self.suppressed:
            self.result.append(escape(data, quote=False))

    def handle_entityref(self, name):
        if not self.suppressed:
            self.result.append(f"&{name};")

    def handle_charref(self, name):
        if not self.suppressed:
            self.result.append(f"&#{name};")


def render():
    revision, articles = upstream_catalog()
    topics = implementations(articles)
    sources = {p.relative_to(SOURCE).as_posix(): p for p in SOURCE.rglob("*.md")
               if p.name != "navigation.md"}
    if articles.keys() - sources.keys():
        raise RuntimeError("The upstream snapshot is missing indexed articles.")
    assets = {p.relative_to(SOURCE).as_posix(): p for p in SOURCE.rglob("*")
              if p.is_file() and p.suffix.lower() in ASSET_SUFFIXES}
    local = set(assets) | {path.removesuffix(".md") + ".html" for path in sources}
    mapped = defaultdict(list)
    for topic in topics:
        for path in topic["upstream"]:
            mapped[path].append(topic)
    files = {}
    for path, source in sorted(sources.items()):
        prefix = "../" * len(PurePosixPath(path).parts)
        engine = markdown.Markdown(extensions=EXTENSIONS, extension_configs={
            "markdown.extensions.toc": {"permalink": True},
            "pymdownx.arithmatex": {"generic": True},
            "pymdownx.tabbed": {"alternate_style": True},
            "pymdownx.highlight": {"use_pygments": False},
        })
        text = source.read_text(encoding="utf-8-sig")
        if text.startswith("---\n"):
            # The pinned corpus uses YAML front matter, mostly for tags.
            front, delimiter, body = text[4:].partition("\n---\n")
            if delimiter:
                text = body
        original = engine.convert(text)
        parser = ArticleMarkup(path, local)
        parser.feed(original)
        parser.close()
        if parser.suppressed:
            raise ValueError(f"Unclosed blocked markup in {path}")
        links = "".join(f'<li><a href="{prefix}algorithms/{topic["id"]}.html">'
                        f'{escape(topic["title"])}</a></li>' for topic in mapped[path])
        pairs = f'<h2>Paired C++23 and Python</h2><ul>{links}</ul>' if links else ""
        nav = f"""<div class="article-nav"><a href="{prefix}catalog.html">Topic catalog</a> ·
<a href="{article_url(path)}">Original publication</a>{pairs}</div>"""
        credit = ("https://github.com/cp-algorithms/cp-algorithms/blob/" + revision + "/src/" + path)
        attribution = f"""<p class="subcategory">Article by CP-Algorithms contributors.
<a href="{credit}">Source at {revision[:12]}</a> ·
<a href="https://creativecommons.org/licenses/by-sa/4.0/">CC BY-SA 4.0</a></p>"""
        title = articles[path]["title"] if path in articles else source.stem.replace("-", " ").title()
        converted = "".join(parser.result)
        if "<h1" not in converted:
            converted = f"<h1>{escape(title)}</h1>\n" + converted
        content = f'<article class="reference-article">{nav}{converted}{attribution}</article>'
        files[path.removesuffix(".md") + ".html"] = site_page(title, content, prefix, reference=True).encode()
    files.update({path: file.read_bytes() for path, file in assets.items()})
    return files, len(sources)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="verify generated articles and figures")
    args = parser.parse_args()
    files, articles = render()
    if args.check:
        actual = {path.relative_to(PAGES).as_posix() for path in PAGES.rglob("*")
                  if path.is_file() and path.relative_to(PAGES).parts[0] != "static"}
        stale = set(files) ^ actual
        stale.update(name for name in files.keys() & actual if (PAGES / name).read_bytes() != files[name])
        if stale:
            sys.exit("Reference build differs: " + ", ".join(sorted(stale)))
    else:
        for name, content in files.items():
            path = PAGES / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(content)
    print(f"{'Verified' if args.check else 'Built'} {articles} articles and {len(files) - articles} assets.")


if __name__ == "__main__":
    main()
