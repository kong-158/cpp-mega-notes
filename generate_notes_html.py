from __future__ import annotations

import shutil
from pathlib import Path
from bs4 import BeautifulSoup
import markdown


ROOT = Path(__file__).resolve().parent
NOTES_DIR = ROOT / "notes"
TARGET_DIRS = [
    NOTES_DIR / "01_cpp_basics",
    NOTES_DIR / "02_data_structures",
    NOTES_DIR / "03_cs106L",
    NOTES_DIR / "04_cs106B",
]
REMOVE_DIRS = [
    NOTES_DIR / "sjtu-cpp",
    NOTES_DIR / "sjtu-data-structures",
    NOTES_DIR / "stanford-cs106b",
    NOTES_DIR / "stanford-cs106l",
]

COURSE_META = {
    "01_cpp_basics": "01 C++ Basics",
    "02_data_structures": "02 Data Structures",
    "03_cs106L": "03 CS106L",
    "04_cs106B": "04 CS106B",
}


def slugify(text: str) -> str:
    text = text.strip().lower()
    chars = []
    last_dash = False
    for ch in text:
        if ch.isalnum():
            chars.append(ch)
            last_dash = False
        elif '\u4e00' <= ch <= '\u9fff':
            chars.append(ch)
            last_dash = False
        elif not last_dash:
            chars.append('-')
            last_dash = True
    slug = ''.join(chars).strip('-')
    return slug or 'section'


def build_toc_and_ids(content_html: str) -> tuple[str, list[tuple[int, str, str]]]:
    soup = BeautifulSoup(content_html, "html.parser")
    headings: list[tuple[int, str, str]] = []
    used_ids: dict[str, int] = {}

    for tag in soup.find_all(["h1", "h2", "h3"]):
        title = tag.get_text(" ", strip=True)
        if not title:
            continue
        base = slugify(title)
        count = used_ids.get(base, 0)
        used_ids[base] = count + 1
        hid = base if count == 0 else f"{base}-{count + 1}"
        tag["id"] = hid
        headings.append((int(tag.name[1]), title, hid))

    for pre in soup.find_all("pre"):
        code = pre.code
        if not code:
            continue
        classes = code.get("class", [])
        if "language-mermaid" in classes or "mermaid" in classes:
            new_pre = soup.new_tag("pre")
            new_pre["class"] = ["mermaid"]
            new_pre.string = code.get_text()
            pre.replace_with(new_pre)

    return str(soup), headings


def render_toc(headings: list[tuple[int, str, str]]) -> str:
    if not headings:
        return '<div class="toc-empty">本页暂无可导航标题</div>'

    items = []
    for level, title, hid in headings:
        items.append(
            f'<a class="toc-link level-{level}" href="#{hid}">{title}</a>'
        )
    return "\n".join(items)


def md_to_html(md_text: str) -> str:
    return markdown.markdown(
        md_text,
        extensions=[
            "extra",
            "tables",
            "fenced_code",
            "sane_lists",
            "md_in_html",
            "attr_list",
            "admonition",
        ],
        output_format="html5",
    )


def build_page(*, title: str, course: str, content_html: str, toc_html: str, prev_link: str, next_link: str) -> str:
    prev_button = f'<a class="pager-btn" href="{prev_link}">← 上一章</a>' if prev_link else '<span class="pager-btn disabled">← 上一章</span>'
    next_button = f'<a class="pager-btn" href="{next_link}">下一章 →</a>' if next_link else '<span class="pager-btn disabled">下一章 →</span>'
    return f'''<!DOCTYPE html>
<html lang="zh-CN">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0" />
  <title>{title}</title>
  <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/highlight.js/11.9.0/styles/github.min.css" media="(prefers-color-scheme: light)">
  <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/highlight.js/11.9.0/styles/github-dark.min.css" media="(prefers-color-scheme: dark)">
  <style>
    :root {{
      --bg: #f6f8fc;
      --panel: rgba(255,255,255,.88);
      --panel-strong: #ffffff;
      --text: #1f2937;
      --muted: #667085;
      --line: #dbe3ef;
      --primary: #2563eb;
      --primary-soft: #e8f0ff;
      --shadow: 0 16px 40px rgba(15, 23, 42, 0.08);
      --code-bg: #f8fafc;
      --quote: #f8fbff;
    }}
    body.dark {{
      --bg: #0b1220;
      --panel: rgba(17,24,39,.92);
      --panel-strong: #111827;
      --text: #e5eefc;
      --muted: #9aa8bf;
      --line: #24324a;
      --primary: #60a5fa;
      --primary-soft: rgba(96,165,250,.12);
      --shadow: 0 18px 40px rgba(0, 0, 0, 0.35);
      --code-bg: #0f172a;
      --quote: #101a2d;
    }}
    * {{ box-sizing: border-box; }}
    html {{ scroll-behavior: smooth; }}
    body {{
      margin: 0;
      color: var(--text);
      background:
        radial-gradient(circle at top left, rgba(37,99,235,.10), transparent 28%),
        radial-gradient(circle at top right, rgba(99,102,241,.10), transparent 24%),
        var(--bg);
      font-family: "Segoe UI", "PingFang SC", "Microsoft YaHei", sans-serif;
      line-height: 1.75;
    }}
    a {{ color: var(--primary); text-decoration: none; }}
    .layout {{ display: grid; grid-template-columns: 300px minmax(0, 1fr); gap: 24px; max-width: 1440px; margin: 0 auto; padding: 24px; }}
    .sidebar {{ position: sticky; top: 20px; align-self: start; max-height: calc(100vh - 40px); overflow: auto; background: var(--panel); border: 1px solid var(--line); border-radius: 22px; box-shadow: var(--shadow); backdrop-filter: blur(12px); padding: 20px; }}
    .content-wrap {{ min-width: 0; }}
    .hero {{ background: var(--panel); border: 1px solid var(--line); border-radius: 24px; box-shadow: var(--shadow); backdrop-filter: blur(12px); padding: 24px 28px; margin-bottom: 20px; }}
    .course-chip {{ display: inline-flex; align-items: center; gap: 8px; padding: 8px 12px; background: var(--primary-soft); border: 1px solid var(--line); border-radius: 999px; color: var(--primary); font-weight: 700; margin-bottom: 14px; }}
    h1 {{ margin: 0; font-size: 2rem; line-height: 1.25; }}
    .subtitle {{ margin-top: 10px; color: var(--muted); }}
    .theme-btn {{ border: 1px solid var(--line); background: var(--panel-strong); color: var(--text); padding: 10px 14px; border-radius: 12px; cursor: pointer; font-size: 14px; }}
    .hero-top {{ display: flex; gap: 16px; align-items: flex-start; justify-content: space-between; flex-wrap: wrap; }}
    .article {{ background: var(--panel); border: 1px solid var(--line); border-radius: 24px; box-shadow: var(--shadow); backdrop-filter: blur(12px); padding: 28px 34px; }}
    .article h1, .article h2, .article h3 {{ scroll-margin-top: 24px; line-height: 1.35; }}
    .article h2 {{ margin-top: 2.2em; padding-bottom: .35em; border-bottom: 1px solid var(--line); }}
    .article h3 {{ margin-top: 1.6em; }}
    .article p, .article li {{ font-size: 16px; }}
    .article img {{ max-width: 100%; border-radius: 12px; }}
    .article table {{ width: 100%; border-collapse: collapse; margin: 1.2rem 0; display: block; overflow-x: auto; }}
    .article th, .article td {{ border: 1px solid var(--line); padding: 10px 12px; vertical-align: top; }}
    .article th {{ background: var(--primary-soft); }}
    .article blockquote {{ margin: 1rem 0; padding: 12px 16px; border-left: 4px solid var(--primary); background: var(--quote); border-radius: 0 12px 12px 0; color: var(--text); }}
    .article pre {{ background: var(--code-bg); border: 1px solid var(--line); border-radius: 16px; padding: 16px; overflow: auto; }}
    .article code {{ font-family: "Cascadia Code", "Consolas", monospace; }}
    .article :not(pre) > code {{ background: var(--primary-soft); padding: .15em .45em; border-radius: 8px; }}
    .toc-title {{ margin: 0 0 12px; font-size: 14px; color: var(--muted); text-transform: uppercase; letter-spacing: .08em; }}
    .toc-link {{ display: block; padding: 8px 10px; color: var(--text); border-radius: 10px; border: 1px solid transparent; margin-bottom: 6px; }}
    .toc-link:hover {{ background: var(--primary-soft); border-color: var(--line); }}
    .level-1 {{ font-weight: 700; }}
    .level-2 {{ padding-left: 18px; }}
    .level-3 {{ padding-left: 34px; color: var(--muted); }}
    details {{ border: 1px solid var(--line); border-radius: 14px; padding: 10px 14px; background: var(--panel-strong); margin: 1rem 0; }}
    summary {{ cursor: pointer; font-weight: 700; }}
    .pager {{ display: flex; justify-content: space-between; gap: 12px; margin-top: 28px; flex-wrap: wrap; }}
    .pager-btn {{ display: inline-flex; align-items: center; justify-content: center; min-width: 140px; padding: 12px 16px; border-radius: 12px; border: 1px solid var(--line); background: var(--panel-strong); color: var(--text); }}
    .pager-btn.disabled {{ opacity: .45; pointer-events: none; }}
    .toc-empty {{ color: var(--muted); font-size: 14px; }}
    @media (max-width: 1100px) {{
      .layout {{ grid-template-columns: 1fr; }}
      .sidebar {{ position: static; max-height: none; }}
      .article {{ padding: 22px 18px; }}
      .hero {{ padding: 20px 18px; }}
    }}
  </style>
</head>
<body>
  <div class="layout">
    <aside class="sidebar">
      <div class="toc-title">目录导航</div>
      {toc_html}
    </aside>
    <main class="content-wrap">
      <section class="hero">
        <div class="hero-top">
          <div>
            <div class="course-chip">📘 {course}</div>
            <h1>{title}</h1>
            <div class="subtitle">Markdown 已转换为增强阅读版 HTML，支持代码高亮、折叠答案、Mermaid 图表、目录导航与深浅色切换。</div>
          </div>
          <button class="theme-btn" id="themeToggle">🌙 深色</button>
        </div>
      </section>
      <article class="article markdown-body">
        {content_html}
        <div class="pager">
          {prev_button}
          {next_button}
        </div>
      </article>
    </main>
  </div>

  <script src="https://cdnjs.cloudflare.com/ajax/libs/highlight.js/11.9.0/highlight.min.js"></script>
  <script src="https://cdn.jsdelivr.net/npm/mermaid@11/dist/mermaid.min.js"></script>
  <script>
    const key = 'cpp-mega-notes-theme';
    const prefersDark = window.matchMedia('(prefers-color-scheme: dark)').matches;
    const storedTheme = localStorage.getItem(key);
    const shouldUseDark = storedTheme ? storedTheme === 'dark' : prefersDark;
    if (shouldUseDark) document.body.classList.add('dark');

    const btn = document.getElementById('themeToggle');
    function syncThemeButton() {{
      btn.textContent = document.body.classList.contains('dark') ? '☀️ 浅色' : '🌙 深色';
    }}
    syncThemeButton();

    btn.addEventListener('click', () => {{
      document.body.classList.toggle('dark');
      localStorage.setItem(key, document.body.classList.contains('dark') ? 'dark' : 'light');
      syncThemeButton();
    }});

    document.querySelectorAll('pre code').forEach((el) => hljs.highlightElement(el));
    mermaid.initialize({{ startOnLoad: true, theme: document.body.classList.contains('dark') ? 'dark' : 'default' }});
  </script>
</body>
</html>
'''


def main() -> None:
    for remove_dir in REMOVE_DIRS:
        if remove_dir.exists():
            shutil.rmtree(remove_dir)

    generated = []

    for target_dir in TARGET_DIRS:
        md_files = sorted(target_dir.glob("*.md"))
        course_name = COURSE_META[target_dir.name]

        for idx, md_file in enumerate(md_files):
            raw_md = md_file.read_text(encoding="utf-8")
            content_html = md_to_html(raw_md)
            content_html, headings = build_toc_and_ids(content_html)
            toc_html = render_toc(headings)

            prev_link = md_files[idx - 1].with_suffix(".html").name if idx > 0 else ""
            next_link = md_files[idx + 1].with_suffix(".html").name if idx < len(md_files) - 1 else ""

            html = build_page(
                title=md_file.stem,
                course=course_name,
                content_html=content_html,
                toc_html=toc_html,
                prev_link=prev_link,
                next_link=next_link,
            )
            out_file = md_file.with_suffix(".html")
            out_file.write_text(html, encoding="utf-8")
            generated.append(out_file)

    print(f"Generated {len(generated)} HTML files.")


if __name__ == "__main__":
    main()