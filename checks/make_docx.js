// Build SWMM1_Lean_Findings.docx from checks/findings_content.json (written by report.py).
const fs = require("fs"), path = require("path");
const { Document, Packer, Paragraph, TextRun, HeadingLevel, Table, TableRow, TableCell, WidthType, ShadingType, ImageRun,
        LevelFormat, AlignmentType, BorderStyle, Footer, PageNumber } = require("docx");
const root = path.join(__dirname, "..");
const B = JSON.parse(fs.readFileSync(path.join(__dirname, "findings_content.json"), "utf8"));
const FONT = "Arial", MONO = "Consolas";
function runs(text, opts = {}) {            // `code` spans become Consolas
  return text.split("`").map((t, i) => new TextRun(Object.assign({ text: t, font: i % 2 ? MONO : FONT, size: i % 2 ? 20 : 22 }, opts))).filter(r => true);
}
function pngSize(buf) { return { w: buf.readUInt32BE(16), h: buf.readUInt32BE(20) }; }
const border = { style: BorderStyle.SINGLE, size: 4, color: "999999" };
const borders = { top: border, bottom: border, left: border, right: border };
const kids = [];
let first = true;
for (const [kind, x] of B) {
  if (kind === "h1") { kids.push(new Paragraph({ heading: first ? HeadingLevel.TITLE : HeadingLevel.HEADING_1, children: [new TextRun({ text: x, font: FONT })] })); first = false; }
  else if (kind === "h2") kids.push(new Paragraph({ heading: HeadingLevel.HEADING_2, children: [new TextRun({ text: x, font: FONT })] }));
  else if (kind === "p") kids.push(new Paragraph({ spacing: { after: 140 }, children: runs(x) }));
  else if (kind === "bullets") for (const it of x) kids.push(new Paragraph({ numbering: { reference: "bul", level: 0 }, spacing: { after: 80 }, children: runs(it) }));
  else if (kind === "code") x.split("\n").forEach((line, i, a) => kids.push(new Paragraph({
      shading: { type: ShadingType.CLEAR, fill: "F2F2F2" }, spacing: { after: i === a.length - 1 ? 140 : 0 }, keepNext: i < a.length - 1,
      children: [new TextRun({ text: line.length ? line : " ", font: MONO, size: 17 })] })));
  else if (kind === "img") {
    const buf = fs.readFileSync(path.join(root, x.path)); const s = pngSize(buf); const w = 620;
    kids.push(new Paragraph({ alignment: AlignmentType.CENTER, keepNext: true, children: [new ImageRun({ type: "png", data: buf, transformation: { width: w, height: Math.round(w * s.h / s.w) },
      altText: { title: x.caption, description: x.caption, name: path.basename(x.path) } })] }));
    kids.push(new Paragraph({ alignment: AlignmentType.CENTER, spacing: { before: 100, after: 160 }, children: [new TextRun({ text: x.caption, font: FONT, size: 18, italics: true })] }));
  } else if (kind === "table") {
    const n = x.head.length, total = 9360;
    const widths = x.widths || Array(n).fill(Math.floor(total / n));
    widths[n - 1] += total - widths.reduce((a, b) => a + b, 0);
    const cell = (t, i, head) => new TableCell({ borders, width: { size: widths[i], type: WidthType.DXA }, margins: { top: 60, bottom: 60, left: 90, right: 90 },
      shading: head ? { type: ShadingType.CLEAR, fill: "DDE6EE" } : undefined,
      children: [new Paragraph({ children: runs(String(t), { bold: head, size: 18 }).map((r, k) => r) })] });
    kids.push(new Table({ width: { size: total, type: WidthType.DXA }, columnWidths: widths,
      rows: [new TableRow({ tableHeader: true, children: x.head.map((t, i) => cell(t, i, true)) })].concat(x.rows.map(r => new TableRow({ cantSplit: true, children: r.map((t, i) => cell(t, i, false)) }))) }));
    kids.push(new Paragraph({ spacing: { after: 140 }, children: [] }));
  }
}
const doc = new Document({
  creator: "Robert E. Dickinson and Claude (Anthropic)", title: "SWMM 1 Runoff Block (1971) in Lean 4: findings",
  styles: { default: { document: { run: { font: FONT, size: 22 } },
    title: { run: { font: FONT, size: 40, bold: true }, paragraph: { spacing: { before: 0, after: 160 }, keepNext: true } },
    heading1: { run: { font: FONT, size: 30, bold: true, color: "1F3A5F" }, paragraph: { spacing: { before: 320, after: 140 }, keepNext: true } },
    heading2: { run: { font: FONT, size: 24, bold: true, color: "1F3A5F" }, paragraph: { spacing: { before: 240, after: 100 }, keepNext: true } } } },
  numbering: { config: [{ reference: "bul", levels: [{ level: 0, format: LevelFormat.BULLET, text: "•", alignment: AlignmentType.LEFT, style: { paragraph: { indent: { left: 540, hanging: 270 } } } }] }] },
  sections: [{ properties: { page: { size: { width: 12240, height: 15840 }, margin: { top: 1440, bottom: 1440, left: 1440, right: 1440 } } },
    footers: { default: new Footer({ children: [new Paragraph({ alignment: AlignmentType.CENTER, children: [new TextRun({ text: "SWMM 1 in Lean 4: findings, v0.2, 12 December 2026   page ", font: FONT, size: 16 }), new TextRun({ children: [PageNumber.CURRENT], font: FONT, size: 16 })] })] }) },
    children: kids }] });
Packer.toBuffer(doc).then(buf => { fs.writeFileSync(path.join(root, "SWMM1_Lean_Findings.docx"), buf); console.log("docx written", buf.length, "bytes"); });
