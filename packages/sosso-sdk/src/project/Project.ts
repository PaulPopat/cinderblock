import path from "node:path";
import fs from "node:fs";
import esbuild from "esbuild";
import crypto from "node:crypto";
import { loadConfig, type CinderblockConfig } from "./loadConfig.ts";
import { compileCinderblock, type BinaryData } from "@cinderblock-lang/legacy-compiler";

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
    fs.writeFileSync(path.resolve(this.#outdir, "app.block"), data);

    try {
      fs.rmSync(path.resolve(this.#outdir, "imports"), { recursive: true });
    } catch {}

    const imports: Array<string> = [];

    for (const root of this.#roots) {
      for (const file of fs.readdirSync(root, { recursive: true, encoding: "utf8" })) {
        if (!file.endsWith(".cb.ts")) continue;
        const filePath = path.resolve(root, file);

        const id = crypto.randomUUID();
        await esbuild.build({
          ...this.#config.esbuild_opts,
          entryPoints: [filePath],
          outfile: path.resolve(this.#outdir, "imports", [id, "js"].join(".")),
          format: "esm",
          bundle: true,
          // minify: true,
          platform: "node",
        });

        imports.push(["imports", [id, "js"].join(".")].join("/"));
      }
    }

    if (this.#config.main) {
      await esbuild.build({
        ...this.#config.esbuild_opts,
        entryPoints: [import.meta.resolve(this.#config.main, this.#root).replace("file://", "")],
        outfile: path.resolve(this.#outdir, "main.js"),
        format: "esm",
        bundle: true,
        // minify: true,
        platform: "node",
      });
    }

    fs.writeFileSync(
      path.resolve(this.#outdir, "metadata.json"),
      JSON.stringify({
        ...metadata,
        imports,
        main: this.#config.main ? "main.js" : undefined,
      }),
    );

    fs.copyFileSync(
      import.meta.resolve("@cinderblock-lang/sosso-runtime/wasm").replace("file://", ""),
      path.resolve(this.#outdir, "CinderBlockRunner.wasm"),
    );

    fs.copyFileSync(
      import.meta.resolve("@cinderblock-lang/sosso-runtime/wasm-map").replace("file://", ""),
      path.resolve(this.#outdir, "CinderBlockRunner.wasm.map"),
    );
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
