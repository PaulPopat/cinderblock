import path from "node:path";
import fs from "node:fs";
import esbuild from "esbuild";
import crypto from "node:crypto";
import { loadConfig, type CinderblockConfig } from "./loadConfig.ts";
import { compileCinderblock, type BinaryData } from "@cinderblock-lang/legacy-compiler";
import { serialiseMetadata } from "./serialiseMetadata.ts";

export class Project {
  readonly #data: BinaryData;
  readonly #root: string;
  readonly #outdir: string;
  readonly #config: CinderblockConfig;

  constructor(baseDir: string, outdir: string, matcher = (filename: string) => filename.endsWith(".cb") && !filename.endsWith(".test.db")) {
    const config = loadConfig(baseDir);

    this.#data = compileCinderblock(
      [baseDir, ...(config.lib_dirs?.map((l) => path.resolve(baseDir, l)) ?? [])].flatMap((root) =>
        fs
          .readdirSync(root, { recursive: true, encoding: "utf-8" })
          .filter(matcher)
          .map((f) => [f, fs.readFileSync(path.resolve(root, f), "utf8")] as [string, string]),
      ),
    );
    this.#root = baseDir;
    this.#outdir = outdir;
    this.#config = config;
  }

  async compile() {
    try {
      fs.mkdirSync(this.#outdir, { recursive: true });
    } catch {}

    const { data, metadata } = this.#data;
    fs.writeFileSync(path.resolve(this.#outdir, "app.block"), Buffer.concat([serialiseMetadata(metadata), data]));
  }

  get root() {
    return this.#root;
  }

  get #roots() {
    return [this.#root, ...(this.#config.lib_dirs?.map((l) => path.resolve(this.#root, l)) ?? [])];
  }

  get types() {
    return this.#data.types;
  }
}
