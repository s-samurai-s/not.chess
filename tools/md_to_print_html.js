const fs = require("fs");
const path = require("path");

const input = process.argv[2];
const output = process.argv[3];

if (!input || !output) {
  console.error("Usage: node tools/md_to_print_html.js input.md output.html");
  process.exit(1);
}

const markdown = fs.readFileSync(input, "utf8");

function escapeHtml(value) {
  return value
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");
}

function inlineFormat(value) {
  return escapeHtml(value).replace(/`([^`]+)`/g, "<code>$1</code>");
}

const lines = markdown.split(/\r?\n/);
const html = [];
let paragraph = [];
let inFence = false;
let fenceLang = "";
let fenceLines = [];
let inHtml = false;
let htmlLines = [];

function flushParagraph() {
  if (paragraph.length === 0) return;
  html.push(`<p>${inlineFormat(paragraph.join(" "))}</p>`);
  paragraph = [];
}

function flushFence() {
  const code = fenceLines.join("\n");
  if (fenceLang === "mermaid") {
    html.push(`<div class="figure"><div class="figure-title">Diagram</div><div class="mermaid">${escapeHtml(code)}</div></div>`);
  } else {
    html.push(`<pre><code>${escapeHtml(code)}</code></pre>`);
  }
  inFence = false;
  fenceLang = "";
  fenceLines = [];
}

for (const line of lines) {
  if (inFence) {
    if (line.startsWith("```")) {
      flushFence();
    } else {
      fenceLines.push(line);
    }
    continue;
  }

  if (inHtml) {
    htmlLines.push(line);
    if (line.trim() === "</div>") {
      html.push(htmlLines.join("\n"));
      htmlLines = [];
      inHtml = false;
    }
    continue;
  }

  if (line.startsWith("```")) {
    flushParagraph();
    inFence = true;
    fenceLang = line.slice(3).trim();
    fenceLines = [];
    continue;
  }

  if (line.trim().startsWith("<div ")) {
    flushParagraph();
    inHtml = true;
    htmlLines = [line];
    continue;
  }

  if (/^# /.test(line)) {
    flushParagraph();
    html.push(`<h1>${inlineFormat(line.slice(2).trim())}</h1>`);
  } else if (/^## /.test(line)) {
    flushParagraph();
    html.push(`<h2>${inlineFormat(line.slice(3).trim())}</h2>`);
  } else if (/^### /.test(line)) {
    flushParagraph();
    html.push(`<h3>${inlineFormat(line.slice(4).trim())}</h3>`);
  } else if (line.trim() === "") {
    flushParagraph();
  } else {
    paragraph.push(line.trim());
  }
}

flushParagraph();
if (inFence) flushFence();
if (inHtml && htmlLines.length) html.push(htmlLines.join("\n"));

const document = `<!doctype html>
<html>
<head>
  <meta charset="utf-8">
  <title>Chess Technical Documentation</title>
  <script src="https://cdn.jsdelivr.net/npm/mermaid@10/dist/mermaid.min.js"></script>
  <style>
    @page { margin: 16mm; }
    body {
      color: #1A1A1A;
      background: #ffffff;
      font-family: "Segoe UI", Arial, sans-serif;
      line-height: 1.55;
      max-width: 980px;
      margin: 0 auto;
      font-size: 11.5pt;
    }
    h1 {
      color: #803380;
      border-bottom: 4px solid #803380;
      padding-bottom: 10px;
      margin-top: 0;
      font-size: 28pt;
    }
    h2 {
      color: #803380;
      border-bottom: 1px solid #E6D9B3;
      margin-top: 28px;
      padding-bottom: 5px;
      break-after: avoid;
    }
    h3 {
      color: #54594D;
      margin-top: 22px;
      break-after: avoid;
    }
    p { margin: 9px 0; }
    code {
      background: #FFFFB3;
      border: 1px solid #E6D9B3;
      border-radius: 4px;
      padding: 1px 4px;
      font-family: Consolas, "Courier New", monospace;
      font-size: 0.92em;
    }
    pre {
      background: #54594D;
      color: #FFFFB3;
      border: 2px solid #803380;
      border-radius: 8px;
      padding: 12px;
      overflow-wrap: anywhere;
      white-space: pre-wrap;
      break-inside: avoid;
    }
    pre code {
      background: transparent;
      border: 0;
      color: inherit;
      padding: 0;
    }
    .figure {
      border: 2px solid #803380;
      background: #fffdf0;
      border-radius: 8px;
      padding: 10px;
      margin: 14px 0;
      break-inside: avoid;
    }
    .figure-title {
      color: #803380;
      font-weight: 700;
      margin-bottom: 6px;
      font-size: 10pt;
    }
    .mermaid {
      text-align: center;
      overflow: visible;
    }
    svg {
      max-width: 100%;
      height: auto !important;
    }
    div[style] {
      break-inside: avoid;
      margin: 12px 0;
    }
  </style>
</head>
<body>
${html.join("\n")}
<script>
  mermaid.initialize({ startOnLoad: true, securityLevel: "loose" });
</script>
</body>
</html>`;

fs.writeFileSync(output, document, "utf8");

