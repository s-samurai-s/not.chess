const fs = require("fs");

const input = process.argv[2];
const output = process.argv[3];

if (!input || !output) {
  console.error("Usage: node tools/md_to_basic_pdf.js input.md output.pdf");
  process.exit(1);
}

const raw = fs.readFileSync(input, "utf8");

function ascii(text) {
  return text
    .replace(/\r/g, "")
    .replace(/[“”]/g, '"')
    .replace(/[‘’]/g, "'")
    .replace(/[—–]/g, "-")
    .replace(/×/g, "x")
    .replace(/→/g, "->")
    .replace(/←/g, "<-")
    .replace(/≤/g, "<=")
    .replace(/≥/g, ">=")
    .replace(/[^\x09\x0A\x0D\x20-\x7E]/g, "");
}

function stripInline(text) {
  return ascii(text)
    .replace(/<br\/?>/gi, " ")
    .replace(/<[^>]+>/g, "")
    .replace(/`([^`]+)`/g, "$1")
    .replace(/\*\*([^*]+)\*\*/g, "$1")
    .trim();
}

function escPdf(text) {
  return text.replace(/\\/g, "\\\\").replace(/\(/g, "\\(").replace(/\)/g, "\\)");
}

const pageW = 595.28;
const pageH = 841.89;
const margin = 42;
const contentW = pageW - margin * 2;

const pages = [];
let ops = [];
let y = pageH - margin;

function newPage() {
  if (ops.length) pages.push(ops.join("\n"));
  ops = [];
  y = pageH - margin;
}

function ensure(linesNeeded, lineHeight) {
  if (y - linesNeeded * lineHeight < margin) newPage();
}

function textOp(x, yy, size, font, text) {
  ops.push(`BT /${font} ${size} Tf ${x.toFixed(2)} ${yy.toFixed(2)} Td (${escPdf(text)}) Tj ET`);
}

function drawRule() {
  ops.push(`0.502 0.2 0.502 RG ${margin.toFixed(2)} ${(y - 4).toFixed(2)} m ${(pageW - margin).toFixed(2)} ${(y - 4).toFixed(2)} l S`);
}

function wrap(text, maxChars) {
  const words = text.split(/\s+/).filter(Boolean);
  const out = [];
  let line = "";
  for (const word of words) {
    if (!line) {
      line = word;
    } else if ((line + " " + word).length <= maxChars) {
      line += " " + word;
    } else {
      out.push(line);
      line = word;
    }
  }
  if (line) out.push(line);
  return out.length ? out : [""];
}

function addText(text, options = {}) {
  const size = options.size || 10.5;
  const font = options.font || "F1";
  const lineHeight = options.lineHeight || size * 1.35;
  const x = options.x || margin;
  const maxChars = Math.max(20, Math.floor((options.width || contentW) / (size * (font === "F2" ? 0.58 : 0.50))));
  const lines = wrap(stripInline(text), maxChars);
  ensure(lines.length, lineHeight);
  for (const line of lines) {
    textOp(x, y, size, font, line);
    y -= lineHeight;
  }
}

function addCode(lines) {
  y -= 4;
  const size = 7.2;
  const lineHeight = 9.2;
  const maxChars = Math.floor(contentW / (size * 0.58));
  for (const srcLine of lines) {
    const clean = ascii(srcLine).replace(/\t/g, "    ");
    const chunks = clean.length ? clean.match(new RegExp(`.{1,${maxChars}}`, "g")) : [""];
    ensure(chunks.length, lineHeight);
    for (const chunk of chunks) {
      textOp(margin + 8, y, size, "F2", chunk);
      y -= lineHeight;
    }
  }
  y -= 6;
}

const lines = raw.split(/\n/);
let paragraph = [];
let inFence = false;
let fence = [];
let fenceLang = "";
let inHtml = false;
let html = [];

function flushParagraph() {
  if (!paragraph.length) return;
  addText(paragraph.join(" "));
  y -= 4;
  paragraph = [];
}

function flushHtml() {
  if (!html.length) return;
  addText("Styled visual/code card:", { size: 10.5 });
  const cleaned = html
    .join("\n")
    .replace(/<pre[^>]*>/gi, "\n")
    .replace(/<\/pre>/gi, "\n")
    .replace(/<div[^>]*>/gi, "")
    .replace(/<\/div>/gi, "\n")
    .replace(/&lt;/g, "<")
    .replace(/&gt;/g, ">")
    .replace(/&amp;/g, "&");
  addCode(cleaned.split(/\n/).filter((line) => line.trim()));
  html = [];
}

for (const line of lines) {
  if (inFence) {
    if (line.startsWith("```")) {
      if (fenceLang === "mermaid") {
        addText("Figure: Mermaid diagram source", { size: 10.5 });
      }
      addCode(fence);
      fence = [];
      fenceLang = "";
      inFence = false;
    } else {
      fence.push(line);
    }
    continue;
  }

  if (inHtml) {
    html.push(line);
    if (line.trim() === "</div>") {
      flushHtml();
      inHtml = false;
    }
    continue;
  }

  if (line.startsWith("```")) {
    flushParagraph();
    inFence = true;
    fenceLang = line.slice(3).trim();
    fence = [];
    continue;
  }

  if (line.trim().startsWith("<div ")) {
    flushParagraph();
    inHtml = true;
    html = [line];
    continue;
  }

  if (line.startsWith("# ")) {
    flushParagraph();
    ensure(4, 20);
    addText(line.slice(2), { size: 22, lineHeight: 28 });
    drawRule();
    y -= 14;
  } else if (line.startsWith("## ")) {
    flushParagraph();
    ensure(3, 18);
    y -= 8;
    addText(line.slice(3), { size: 16, lineHeight: 21 });
    drawRule();
    y -= 8;
  } else if (line.startsWith("### ")) {
    flushParagraph();
    ensure(2, 15);
    y -= 5;
    addText(line.slice(4), { size: 13, lineHeight: 17 });
    y -= 2;
  } else if (!line.trim()) {
    flushParagraph();
  } else {
    paragraph.push(line);
  }
}

flushParagraph();
if (fence.length) addCode(fence);
flushHtml();
if (ops.length) pages.push(ops.join("\n"));

const objects = [];
function addObject(body) {
  objects.push(body);
  return objects.length;
}

const catalogId = 1;
const pagesId = 2;
objects[0] = "";
objects[1] = "";
const font1Id = addObject("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>");
const font2Id = addObject("<< /Type /Font /Subtype /Type1 /BaseFont /Courier >>");

const pageIds = [];
for (const content of pages) {
  const stream = content + "\n";
  const contentId = addObject(`<< /Length ${Buffer.byteLength(stream, "binary")} >>\nstream\n${stream}endstream`);
  const pageId = addObject(`<< /Type /Page /Parent ${pagesId} 0 R /MediaBox [0 0 ${pageW} ${pageH}] /Resources << /Font << /F1 ${font1Id} 0 R /F2 ${font2Id} 0 R >> >> /Contents ${contentId} 0 R >>`);
  pageIds.push(pageId);
}

objects[catalogId - 1] = `<< /Type /Catalog /Pages ${pagesId} 0 R >>`;
objects[pagesId - 1] = `<< /Type /Pages /Kids [${pageIds.map((id) => `${id} 0 R`).join(" ")}] /Count ${pageIds.length} >>`;

let pdf = "%PDF-1.4\n";
const offsets = [0];
for (let i = 0; i < objects.length; i++) {
  offsets.push(Buffer.byteLength(pdf, "binary"));
  pdf += `${i + 1} 0 obj\n${objects[i]}\nendobj\n`;
}
const xref = Buffer.byteLength(pdf, "binary");
pdf += `xref\n0 ${objects.length + 1}\n0000000000 65535 f \n`;
for (let i = 1; i < offsets.length; i++) {
  pdf += `${String(offsets[i]).padStart(10, "0")} 00000 n \n`;
}
pdf += `trailer\n<< /Size ${objects.length + 1} /Root ${catalogId} 0 R >>\nstartxref\n${xref}\n%%EOF\n`;

fs.writeFileSync(output, pdf, "binary");

