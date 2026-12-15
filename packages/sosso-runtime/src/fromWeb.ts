import type { AppMetadata } from "./AppMetadata.ts";
import { CinderBlockBinary } from "./CinderBlockBinary.ts";

export async function fromWeb(url: string) {
  if (!url.endsWith("/")) url = url + "/";
  console.log(url);
  const data = await fetch(url + ".cinder/app.block").then((r) => r.arrayBuffer());
  const metadata: AppMetadata = await fetch(url + ".cinder/metadata.json").then((r) => r.json() as any);

  let globals: Record<string, unknown> = {};
  try {
    globals = await metadata.imports
      .map((f) => import(url + ".cinder/" + f))
      .reduce((existing, imported) => existing.then((p) => imported.then((i) => ({ ...p, ...i }))), Promise.resolve({} as Record<string, any>));
  } catch (err) {
    console.error(err);
  }

  const main = metadata.main ? await import(url + ".cinder/" + metadata.main).then((m) => m.default) : undefined;

  return CinderBlockBinary.FromMemory(data, metadata, globals, main);
}
