// Convierte los íconos de la web de la central (SVG/PNG) a imágenes de LVGL (ARGB8888).
//
// Requisitos: Node.js (npm). La primera vez, desde la raíz del proyecto:
//     npm install --prefix tools/.icongen @resvg/resvg-js@2.6.2
// Uso:
//     node tools/gen_icons.mjs [carpeta de imágenes de la web]
//     (por defecto C:/CODE/cdi/web/src/images)
// Genera main/icons/ui_icons.c y main/icons/ui_icons.h.
import { createRequire } from "node:module";
import { mkdirSync, readFileSync, writeFileSync } from "node:fs";
import { dirname, extname, join } from "node:path";
import { fileURLToPath } from "node:url";

const root = join(dirname(fileURLToPath(import.meta.url)), "..");
const require = createRequire(join(root, "tools", ".icongen", "package.json"));
const { Resvg } = require("@resvg/resvg-js");

const SRC = process.argv[2] ?? "C:/CODE/cdi/web/src/images";
const OUT = join(root, "main", "icons");
const SIZE = 36; // px: cada ícono se ajusta dentro de este cuadrado sin deformarse

// nombre en C -> archivo de la web
const ICONS = {
    bell: "bell.svg",
    fault: "fault.svg",
    disconnect: "disconnect.svg",
    check: "check.svg",
    robbery: "robbery_red.png",
    ground: "groundconnection.svg",
    test: "test.svg",
    extinction: "extinction.png",
    battery_fault: "batteryfault.svg",
    power_fault: "powersupplyfault.svg",
    network_fault: "networkfault.svg",
    reset: "reset.svg",
    config: "config.svg",
};

function render(file) {
    const mime = extname(file) === ".svg" ? "image/svg+xml" : "image/png";
    const data = readFileSync(join(SRC, file)).toString("base64");
    const svg = `<svg xmlns="http://www.w3.org/2000/svg" width="${SIZE}" height="${SIZE}">`
        + `<image width="${SIZE}" height="${SIZE}" href="data:${mime};base64,${data}"/></svg>`;
    const { pixels } = new Resvg(svg).render(); // RGBA con alfa premultiplicado
    const out = [];
    for (let i = 0; i < pixels.length; i += 4) {
        const a = pixels[i + 3];
        const straight = (v) => (a ? Math.min(255, Math.round((v * 255) / a)) : 0);
        out.push(straight(pixels[i + 2]), straight(pixels[i + 1]), straight(pixels[i]), a); // B G R A
    }
    if (!out.some((v, i) => i % 4 === 3 && v)) throw new Error(`${file}: quedó vacío`);
    return out;
}

const NOTE = "/* Generado por tools/gen_icons.mjs: no editar. */\n";
let c = NOTE + '#include "ui_icons.h"\n';
let h = NOTE + '#pragma once\n#include "lvgl.h"\n\n';

for (const [name, file] of Object.entries(ICONS)) {
    const bytes = render(file);
    const rows = [];
    for (let i = 0; i < bytes.length; i += 24)
        rows.push("    " + bytes.slice(i, i + 24).map((v) => "0x" + v.toString(16).padStart(2, "0")).join(",") + ",");
    c += `\n/* ${file} */\nstatic const uint8_t ${name}_map[] = {\n${rows.join("\n")}\n};\n`
        + `const lv_image_dsc_t ui_icon_${name} = {\n`
        + `    .header = { .magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_ARGB8888,\n`
        + `                .w = ${SIZE}, .h = ${SIZE}, .stride = ${SIZE * 4} },\n`
        + `    .data_size = sizeof(${name}_map),\n    .data = ${name}_map,\n};\n`;
    h += `extern const lv_image_dsc_t ui_icon_${name};\n`;
    console.log(`${file} -> ui_icon_${name}`);
}

mkdirSync(OUT, { recursive: true });
writeFileSync(join(OUT, "ui_icons.c"), c);
writeFileSync(join(OUT, "ui_icons.h"), h);
