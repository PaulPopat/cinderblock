import type { AppMetadata } from "@cinderblock-lang/legacy-compiler";

function makeString(data: string) {
  const length = Buffer.from(new Uint8Array(4));
  length.writeUInt32LE(data.length, 0);
  return Buffer.concat([length, Buffer.from(data, "utf8")]);
}

function makeArray<T>(input: Array<T>, mapper: (item: T) => Buffer) {
  const length = Buffer.from(new Uint8Array(4));
  length.writeUInt32LE(input.length, 0);
  return Buffer.concat([length, ...input.map(mapper)]);
}

export function serialiseMetadata(metadata: AppMetadata) {
  const length = Buffer.from(new Uint8Array(4));
  length.writeUInt32LE(Object.keys(metadata.funcs).length, 0);
  return makeArray(Object.entries(metadata.funcs), ([key, value]) =>
    Buffer.concat([
      makeString(key),
      makeString(value.id),
      makeArray(value.tags, ({ key, value }) => Buffer.concat([makeString(key), makeString(value)])),
    ]),
  );
}
