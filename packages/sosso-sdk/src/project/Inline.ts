import { compileCinderblock, type BinaryData } from "@cinderblock-lang/legacy-compiler";
import fs from "node:fs";
import { serialiseMetadata } from "./serialiseMetadata.ts";
import path from "node:path";

export class Inline {
  readonly #data: BinaryData;

  constructor(code: string, root = path.resolve("."), matcher = (filename: string) => filename.endsWith(".cb") && !filename.endsWith(".test.db")) {
    this.#data = compileCinderblock([
      ["inline", code],
      ...fs
        .readdirSync(root, { recursive: true, encoding: "utf-8" })
        .filter(matcher)
        .map((f) => [f, fs.readFileSync(path.resolve(root, f), "utf8")] as [string, string]),
    ]);
  }

  compile(outdir: string) {
    try {
      fs.mkdirSync(outdir, { recursive: true });
    } catch {}

    const { data, metadata } = this.#data;
    fs.writeFileSync(path.resolve(outdir, "app.block"), Buffer.concat([serialiseMetadata(metadata), data]));
  }

  get types() {
    return this.#data.types;
  }
}
