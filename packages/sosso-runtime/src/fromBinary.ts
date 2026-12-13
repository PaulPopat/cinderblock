import fs from "node:fs/promises";
import path from "node:path";
import type { AppMetadata } from "./AppMetadata.ts";
import { CinderBlockBinary } from "./CinderBlockBinary.ts";

export async function fromBinary(dir: string) {
  const cinder_dir = dir.includes(".cinder") ? dir : path.resolve(dir, ".cinder");
  const data = await fs.readFile(path.resolve(cinder_dir, "app.block"));
  const metadata: AppMetadata = JSON.parse(await fs.readFile(path.resolve(cinder_dir, "metadata.json"), "utf8"));

  let globals: Record<string, unknown> = {};
  try {
    globals = await metadata.imports
      .map((f) => import(path.resolve(cinder_dir, f)))
      .reduce((existing, imported) => existing.then((p) => imported.then((i) => ({ ...p, ...i }))), Promise.resolve({} as Record<string, any>));
  } catch (err) {
    console.error(err);
  }

  const main = metadata.main ? await import(path.resolve(cinder_dir, "main.js")).then((m) => m.default) : undefined;

  return CinderBlockBinary.FromMemory(data.buffer, metadata, globals, main);
}
