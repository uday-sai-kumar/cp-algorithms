"""Build printable C++23 and Python cheat sheets from the website's card data."""

import argparse
from dataclasses import dataclass
from functools import cache
from itertools import groupby
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from pygments.lexers import CppLexer, PythonLexer
from pygments.token import Comment, Keyword, Name, Number, String
from reportlab.lib.colors import Color, HexColor, white
from reportlab.lib.pagesizes import A4
from reportlab.lib.utils import simpleSplit
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.pdfgen.canvas import Canvas


ROOT = Path(__file__).resolve().parents[1]
SITE_URL = "https://uday-sai-kumar.github.io/cp-algorithms/docs/"
WIDTH, HEIGHT = A4
MARGIN, GUTTER = 35, 21
PAGE_WIDTH = WIDTH - 2 * MARGIN
COL_WIDTH = (PAGE_WIDTH - GUTTER) / 2
CONTENT_TOP, CONTENT_BOTTOM = HEIGHT - 129, 52
CARD_GAP, CODE_PAD, GROUP_GAP = 9, 7, 4
CODE_SIZE, CODE_LEADING = 8.25, 10.15
APPENDIX_ID = "toolkit-iteration-recursion"
APPENDIX_TITLE = "Iteration and recursion"
APPENDIX_TOP = CONTENT_TOP - 23
VERSIONS = ("iterative", "recursive")

INK = HexColor("#172a39")
BODY = HexColor("#304b5a")
TEAL = HexColor("#10675f")
RULE = HexColor("#c7dbdb")
PANEL = HexColor("#edf4f4")
SYNTAX = (
    (Comment.Preproc, HexColor("#12667c")),
    (Comment, HexColor("#4f6777")),
    (Keyword, HexColor("#12667c")),
    (Name.Builtin, HexColor("#12667c")),
    (Name.Function, HexColor("#24487b")),
    (String, HexColor("#82345e")),
    (Number, HexColor("#82345e")),
)

TOPIC_SUMMARIES = {
    "program-io": "Choose a contest input strategy and buffer output when it fits memory.",
    "numeric-types": "Choose a numeric representation, then check overflow, division, and precision.",
    "control-functions": "Branch on a value, control traversal, and pass or return data.",
    "iteration-text": "Traverse values on demand and keep text boundaries distinct from byte boundaries.",
    "core-collections": "Choose a container by lookup order, end operations, and invalidation rules.",
    "collection-recipes": "Count occurrences, group records, and maintain precedence or recency.",
    "sorting-search": "Sort by a key, find equal values, and build prefix totals.",
    "program-design": "Manage state and lifetimes, express template requirements, and check assumptions.",
    "net-traversal": "Explore reachability, order dependencies, and identify strongly connected components.",
    "net-shortest-paths": "Pick the shortest-path routine that matches the edge weights and query.",
    "net-trees-flow": "Preprocess trees, connect components cheaply, and route flow or matches.",
    "ds-range-connectivity": "Choose an update and query strategy for components or intervals.",
    "dp-fundamentals": "Define the state, transitions, and base cases before choosing storage.",
    "greedy-scheduling": "Use a provable selection rule to schedule tasks or partition resources.",
    "toolkit-techniques": "Exploit monotonicity, maintain a moving range, or detect a cycle.",
    "math-foundations": "Check the integer and modulus assumptions before using a formula or routine.",
    "string-patterns": "Use exact pattern search, string preprocessing, or a prefix index.",
    "geo-integer": "Use orientation, distance, and coordinate bounds to reason about planar points.",
    "toolkit-array-grid": "Handle index boundaries, coordinate transforms, and rectangular ranges.",
    "toolkit-iteration-recursion": "Compare loop state, explicit stacks, and recursive calls.",
}


@dataclass(frozen=True)
class CodeRow:
    spans: tuple[tuple[str, Color], ...]
    indent: int = 0
    continued: bool = False


@dataclass(frozen=True)
class TextBlock:
    lines: tuple[str, ...]
    font: str
    size: float
    leading: float
    color: Color

    @property
    def height(self):
        return len(self.lines) * self.leading


@dataclass(frozen=True)
class Card:
    id: str
    section_id: str
    section_heading: TextBlock
    title: TextBlock
    purpose: TextBlock
    costs: TextBlock
    panels: tuple[tuple[CodeRow, ...], ...]
    note: TextBlock
    url: str

    @property
    def width(self):
        return PAGE_WIDTH if len(self.panels) > 1 else COL_WIDTH

    @property
    def code_height(self):
        return max(map(len, self.panels)) * CODE_LEADING + 2 * CODE_PAD

    @property
    def height(self):
        return (self.title.height + self.purpose.height + self.costs.height
                + 4 + self.code_height + 4 + self.note.height)


@dataclass(frozen=True)
class Page:
    section_ids: tuple[str, ...]
    title_id: str
    title: str
    category: str
    website: str
    columns: tuple[tuple[Card, ...], tuple[Card, ...]]
    pairs: tuple[Card, ...] = ()


def card_sources(card, language):
    if "versions" in card:
        return tuple(card["versions"][version][language] for version in VERSIONS)
    return (card[language],)


def select_typeface(name, candidates, characters):
    for path in candidates:
        if path.is_file():
            font = TTFont(name, str(path))
            if all(ord(char) in font.face.charWidths for char in characters):
                pdfmetrics.registerFont(font)
                return True
    return False


def register_fonts(sections):
    body_chars = {char for entry in sections for char in entry["title"] if ord(char) > 127}
    for entry in sections:
        for card in entry["cards"]:
            for field in ("title", "purpose", "note", "time", "space"):
                body_chars.update(char for char in card.get(field, "") if ord(char) > 127)
    system_fonts = Path("/System/Library/Fonts")
    linux_fonts = Path("/usr/share/fonts/truetype/dejavu")
    windows_fonts = Path("C:/Windows/Fonts")
    for name, mac, linux, windows in (
        ("Sheet", "Arial.ttf", "DejaVuSans.ttf", "arial.ttf"),
        ("Sheet-Bold", "Arial Bold.ttf", "DejaVuSans-Bold.ttf", "arialbd.ttf"),
    ):
        if not select_typeface(name, (system_fonts / "Supplemental" / mac,
                                      linux_fonts / linux, windows_fonts / windows), body_chars):
            raise SystemExit("Install Arial or DejaVu Sans to render the sheet's mathematical symbols.")
    code_chars = {char for entry in sections for card in entry["cards"]
                  for lang in ("cpp", "python") for source in card_sources(card, lang)
                  for char in source if ord(char) > 127}
    found_mono = select_typeface("Sheet-Code",
                                 (linux_fonts / "DejaVuSansMono.ttf", system_fonts / "Menlo.ttc",
                                  windows_fonts / "consola.ttf"), code_chars)
    if code_chars and not found_mono:
        raise SystemExit("Install DejaVu Sans Mono, Menlo, or Consolas to render the snippets.")
    return "Sheet-Code" if found_mono else "Courier"


def prose(value, *, font="Sheet", size=8.9, leading=11.3, color=BODY, width=COL_WIDTH):
    display = value.replace("–", "-").replace("—", "-")
    lines = tuple(simpleSplit(display, font, size, width))
    if any(pdfmetrics.stringWidth(line, font, size) > width for line in lines):
        raise ValueError(f"Prose too wide for its allocated space: {value!r}")
    return TextBlock(lines, font, size, leading, color)


def syntax_lines(source, lexer):
    if not source.endswith("\n") or "\r" in source:
        raise ValueError("Code must use LF line endings and end with a newline.")
    source = source.expandtabs(4)
    tokens = tuple(lexer.get_tokens_unprocessed(source))
    if "".join(value for _, _, value in tokens) != source:
        raise ValueError("Syntax lexer did not preserve the source.")
    line = []
    for _, token, value in tokens:
        color = next((color for parent, color in SYNTAX if token in parent), INK)
        for char in value:
            if char == "\n":
                yield line
                line = []
            else:
                line.append((char, color))


def wrap_line(line, mono):
    size = len(line)
    fit_width = COL_WIDTH - 2 * CODE_PAD
    unit = pdfmetrics.stringWidth("M", mono, CODE_SIZE)
    wrap_indent = min(8, size - len("".join(char for char, _ in line).lstrip()) + 2)
    offset = 0
    while True:
        indent = wrap_indent if offset else 0
        occupied = indent * unit
        stop = offset
        while stop < size:
            width = pdfmetrics.stringWidth(line[stop][0], mono, CODE_SIZE)
            if occupied + width > fit_width:
                break
            occupied += width
            stop += 1
        if stop < size:
            earliest = offset + (stop - offset) * 2 // 3
            breaks = (position for position in range(stop, earliest, -1)
                      if line[position - 1][0] in " ,;(")
            stop = next(breaks, stop)
            if stop <= offset:
                raise ValueError("Code glyph too wide for a column.")
        spans = tuple(("".join(char for char, _ in group), color)
                      for color, group in groupby(line[offset:stop], key=lambda pair: pair[1]))
        yield CodeRow(spans, indent, offset > 0)
        if stop == size:
            break
        offset = stop


def layout_card(data, section, heading, language, lexer, mono, base_url):
    sources = card_sources(data, language)
    width = PAGE_WIDTH if len(sources) > 1 else COL_WIDTH
    separator = " · " if len(sources) > 1 else "    "
    cost = f"Time  {data['time']}{separator}Space  {data['space']}" if "time" in data else ""
    panels = tuple(tuple(row for line in syntax_lines(source, lexer)
                         for row in wrap_line(line, mono)) for source in sources)
    return Card(
        data["id"],
        section["id"],
        heading,
        prose(data["title"], font="Sheet-Bold", size=12, leading=14.4, color=INK, width=width),
        prose(data["purpose"], width=width),
        prose(cost, font="Sheet-Bold", size=8.2, leading=10.6, color=TEAL, width=width),
        panels,
        prose(data["note"], size=8.4, leading=10.6, width=width),
        f"{base_url}cheatsheets/{section['sheet']}.html#sheet-{data['id']}-{language}",
    )


def paginate(cards):
    """Balance contiguous columns while keeping cards together and counting pages first."""
    count = len(cards)
    capacity = CONTENT_TOP - CONTENT_BOTTOM
    heights = [0]
    for card in cards:
        if card.height > capacity:
            raise ValueError(f"Card too tall for one column: {card.title.lines[0]}")
        heights.append(heights[-1] + card.height + CARD_GAP)

    def height(start, end):
        return heights[end] - heights[start] - CARD_GAP if start < end else 0

    def headings(start, end):
        return sum(next(group).section_heading.height + GROUP_GAP
                   for _, group in groupby(cards[start:end], key=lambda card: card.section_id))

    @cache
    def best(start):
        if start == count:
            return (0, 0), ()
        choices = []
        for middle in range(start + 1, count + 1):
            left_cards = height(start, middle)
            if left_cards > capacity:
                break
            for end in range(middle, count + 1):
                right_cards = height(middle, end)
                if right_cards > capacity:
                    break
                left, right = left_cards, right_cards
                if cards[start].section_id != cards[end - 1].section_id:
                    left += headings(start, middle)
                    right += headings(middle, end)
                if max(left, right) > capacity:
                    continue
                (pages, imbalance), tail = best(end)
                unused = (capacity - left) ** 2 + (capacity - right) ** 2
                score = (pages + 1, imbalance + unused)
                choices.append((score, ((cards[start:middle], cards[middle:end]), *tail)))
        return min(choices, key=lambda choice: choice[0])

    return best(0)[1]


def paginate_pairs(cards):
    """Keep each comparison together below its column headings."""
    capacity = APPENDIX_TOP - CONTENT_BOTTOM
    for card in cards:
        if card.height > capacity:
            raise ValueError(f"Pair too tall for an appendix page: {card.title.lines[0]}")

    @cache
    def best(start):
        if start == len(cards):
            return (0, 0), ()
        choices = []
        remaining = capacity
        for end in range(start + 1, len(cards) + 1):
            remaining -= cards[end - 1].height
            if remaining < 0:
                break
            (pages, unused), tail = best(end)
            choices.append(((pages + 1, unused + remaining ** 2), (cards[start:end], *tail)))
            remaining -= CARD_GAP
        return min(choices, key=lambda choice: choice[0])

    return best(0)[1]


def draw_text(canvas, block, x, y):
    canvas.setFillColor(block.color)
    canvas.setFont(block.font, block.size)
    for line in block.lines:
        canvas.drawString(x, y - block.size, line)
        y -= block.leading
    return y


def wrap_marker(canvas, x, y):
    canvas.setStrokeColor(TEAL)
    canvas.setLineWidth(0.55)
    path = canvas.beginPath()
    path.moveTo(x, y + 3)
    path.lineTo(x, y)
    path.lineTo(x + 4, y)
    path.moveTo(x + 2.5, y + 1.5)
    path.lineTo(x + 4, y)
    path.lineTo(x + 2.5, y - 1.5)
    canvas.drawPath(path)


def draw_code_panel(canvas, rows, x, y, code_height, mono):
    canvas.setFillColor(PANEL)
    canvas.roundRect(x, y - code_height, COL_WIDTH, code_height, 4, fill=1, stroke=0)
    unit = pdfmetrics.stringWidth("M", mono, CODE_SIZE)
    baseline = y - CODE_PAD - CODE_SIZE + 1
    for row in rows:
        if row.continued:
            wrap_marker(canvas, x + 2, baseline + 1.6)
        text = canvas.beginText(x + CODE_PAD + unit * row.indent, baseline)
        text.setFont(mono, CODE_SIZE)
        for span, color in row.spans:
            text.setFillColor(color)
            text.textOut(span)
        canvas.drawText(text)
        baseline -= CODE_LEADING


def draw_card(canvas, card, x, y, mono):
    bottom = y - card.height
    title_top = y
    y = draw_text(canvas, card.title, x, y)
    canvas.linkURL(card.url, (x, y, x + card.width, title_top), thickness=0)
    y = draw_text(canvas, card.purpose, x, y)
    y = draw_text(canvas, card.costs, x, y) - 4
    for column, rows in enumerate(card.panels):
        draw_code_panel(canvas, rows, x + column * (COL_WIDTH + GUTTER), y,
                        card.code_height, mono)
    y = draw_text(canvas, card.note, x, y - card.code_height - 4)
    if abs(y - bottom) > 0.01 or bottom < CONTENT_BOTTOM - 0.01:
        raise ValueError("Card exceeded its measured column space.")
    return y - CARD_GAP


def draw_header(canvas, page, label, first):
    canvas.setStrokeColor(TEAL)
    canvas.setLineWidth(3)
    canvas.line(MARGIN, HEIGHT - 35, MARGIN + 31, HEIGHT - 35)
    canvas.setFillColor(TEAL)
    canvas.setFont("Sheet-Bold", 8.6)
    version = "PYTHON 3.10+" if label == "Python" else label
    eyebrow = f"{version} / {page.category.upper()}"
    canvas.drawString(MARGIN + 41, HEIGHT - 37.9, eyebrow)

    title = f"{label} programming and contests" if first else page.title
    title_size = 28
    while pdfmetrics.stringWidth(title, "Sheet-Bold", title_size) > WIDTH - 2 * MARGIN:
        title_size -= 0.5
    canvas.setFillColor(INK)
    canvas.setFont("Sheet-Bold", title_size)
    canvas.drawString(MARGIN, HEIGHT - 79, title)
    subtitle = (
        "Language reference and contest templates. Card titles open the online snippets."
        if first else TOPIC_SUMMARIES.get(page.title_id, "")
    )
    canvas.setFont("Sheet", 10.4)
    canvas.setFillColor(BODY)
    canvas.drawString(MARGIN, HEIGHT - 102, subtitle)
    canvas.setStrokeColor(TEAL)
    canvas.setLineWidth(1.1)
    canvas.line(MARGIN, HEIGHT - 116, WIDTH - MARGIN, HEIGHT - 116)


def draw_footer(canvas, page, page_number, count, destinations, base_url):
    canvas.setStrokeColor(RULE)
    canvas.setLineWidth(0.65)
    canvas.line(MARGIN, 44, WIDTH - MARGIN, 44)
    x, y = MARGIN, 28
    font, size = "Sheet", 8
    for label, destination, external in (*destinations,
                                          ("Online cheat sheet", base_url + page.website, True)):
        active = destination == {
            "Language and library": "language",
            "Contest algorithms": "algorithms",
            APPENDIX_TITLE: APPENDIX_ID,
        }[page.category]
        chosen = "Sheet-Bold" if active else font
        canvas.setFillColor(TEAL if active else BODY)
        canvas.setFont(chosen, size)
        canvas.drawString(x, y, label)
        width = pdfmetrics.stringWidth(label, chosen, size)
        rectangle = (x, y - 2, x + width, y + size)
        if external:
            canvas.linkURL(destination, rectangle, thickness=0)
        else:
            canvas.linkRect("", destination, rectangle, relative=0, thickness=0)
        x += width + 17
    cards = (*page.columns[0], *page.columns[1], *page.pairs)
    if any(row.continued for card in cards for panel in card.panels for row in panel):
        wrap_marker(canvas, x, y + 2)
        canvas.setFillColor(BODY)
        canvas.setFont(font, size)
        canvas.drawString(x + 8, y, "Visual line wrap")
    canvas.setFillColor(TEAL)
    canvas.setFont("Sheet-Bold", size)
    canvas.drawRightString(WIDTH - MARGIN, y, f"{page_number} / {count}")


def build_pages(sections, language, mono, base_url):
    lexer = CppLexer() if language == "cpp" else PythonLexer()
    topics = {section["id"]: section for section in sections}
    language_topics = [s["id"] for s in sections if s["sheet"] == "language"]
    opening = ("toolkit-techniques", "toolkit-array-grid", "ds-range-connectivity")
    algorithm_topics = [*opening, *(s["id"] for s in sections
                         if s["sheet"] == "algorithms" and s["id"] not in (*opening, APPENDIX_ID))]
    pages = []
    paired_cards = []
    for category, section_ids in (
        ("Language and library", language_topics),
        ("Contest algorithms", algorithm_topics),
        (APPENDIX_TITLE, (APPENDIX_ID,)),
    ):
        cards = []
        for section_id in section_ids:
            section = topics[section_id]
            heading = prose(section["title"], font="Sheet-Bold", size=9.2,
                            leading=11.6, color=TEAL)
            for data in section["cards"]:
                card = layout_card(data, section, heading, language, lexer, mono, base_url)
                target = paired_cards if "versions" in data else cards
                target.append(card)
        website = f"cheatsheets/{topics[section_ids[0]]['sheet']}.html"
        for columns in paginate(tuple(cards)):
            ordered = tuple(dict.fromkeys(card.section_id for column in columns for card in column))
            title_id = ordered[0]
            if len(ordered) > 1:
                # The longest topic is the page title. Smaller adjacent topics
                # keep their own headings in the columns.
                counts = {key: sum(card.height for column in columns for card in column
                                   if card.section_id == key) for key in ordered}
                title_id = max(counts, key=counts.get)
            pages.append(Page(ordered, title_id, topics[title_id]["title"], category, website, columns))
    for pairs in paginate_pairs(tuple(paired_cards)):
        pages.append(Page((APPENDIX_ID,), APPENDIX_ID, APPENDIX_TITLE, APPENDIX_TITLE,
                          "cheatsheets/algorithms.html", ((), ()), pairs))
    return pages


def render_pdf(path, pages, label, mono, base_url):
    canvas = Canvas(str(path), pagesize=A4, pageCompression=1, invariant=1)
    canvas.setTitle(f"{label} Programming and Competitive Programming Cheat Sheet")
    canvas.setSubject("Language reference and competitive programming templates")
    destinations = [
        ("Language and library", "language", False),
        ("Algorithms", "algorithms", False),
        (APPENDIX_TITLE, APPENDIX_ID, False),
    ]
    category_bookmarks = {"Language and library": "language", "Contest algorithms": "algorithms",
                          APPENDIX_TITLE: APPENDIX_ID}
    topics = set()
    chapters = set()

    for number, page in enumerate(pages, 1):
        if page.category not in chapters:
            chapter = category_bookmarks[page.category]
            canvas.bookmarkPage(chapter)
            canvas.addOutlineEntry(page.category, chapter, closed=True)
            chapters.add(page.category)
        canvas.setFillColor(white)
        canvas.rect(0, 0, WIDTH, HEIGHT, fill=1, stroke=0)
        draw_header(canvas, page, label, number == 1)
        for col, cards in enumerate(page.columns):
            x, y = MARGIN + col * (COL_WIDTH + GUTTER), CONTENT_TOP
            for section_id, items in groupby(cards, key=lambda card: card.section_id):
                group = tuple(items)
                heading = group[0].section_heading
                if section_id != APPENDIX_ID and section_id not in topics:
                    canvas.bookmarkHorizontalAbsolute(section_id, y + 10, left=x)
                    canvas.addOutlineEntry(" ".join(heading.lines), section_id, level=1)
                    topics.add(section_id)
                if len(page.section_ids) > 1:
                    y = draw_text(canvas, heading, x, y) - GROUP_GAP
                for card in group:
                    y = draw_card(canvas, card, x, y, mono)
        if page.pairs:
            canvas.setFillColor(TEAL)
            canvas.setFont("Sheet-Bold", 9.2)
            for column, version in enumerate(VERSIONS):
                x = MARGIN + column * (COL_WIDTH + GUTTER)
                canvas.drawString(x, CONTENT_TOP - 9.2, version.upper())
            y = APPENDIX_TOP
            for card in page.pairs:
                destination = f"pair-{card.id}"
                canvas.bookmarkHorizontalAbsolute(destination, y + 9, left=MARGIN)
                canvas.addOutlineEntry(" ".join(card.title.lines), destination, level=1)
                y = draw_card(canvas, card, MARGIN, y, mono)
        draw_footer(canvas, page, number, len(pages), destinations, base_url)
        canvas.showPage()
    canvas.save()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output-dir", type=Path, default=ROOT / "docs/cheatsheets")
    parser.add_argument("--base-url", default=SITE_URL, help="public URL of the documentation root")
    args = parser.parse_args()
    base_url = args.base_url.rstrip("/") + "/"
    sections = []
    for filename in ("language", "algorithms-structures", "algorithms-toolkit"):
        source = ROOT / "sheets" / f"{filename}.json"
        name = "language" if filename == "language" else "algorithms"
        sections.extend(dict(section, sheet=name)
                        for section in json.loads(source.read_text(encoding="utf-8")))
    mono = register_fonts(sections)
    args.output_dir.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=args.output_dir) as staging:
        results = []
        for language, label, filename in (
            ("cpp", "C++23", "cpp23.pdf"), ("python", "Python", "python.pdf"),
        ):
            path = Path(staging) / filename
            pages = build_pages(sections, language, mono, base_url)
            render_pdf(path, pages, label, mono, base_url)
            results.append((path, len(pages)))
        for path, count in results:
            output = args.output_dir / path.name
            path.replace(output)
            print(f"{output} ({count} pages)")


if __name__ == "__main__":
    main()
