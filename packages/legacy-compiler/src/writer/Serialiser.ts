export abstract class Serialiser {
  abstract serialise(): Buffer;

  makeArray<T>(input: Array<T>, mapper: (item: T) => Buffer) {
    const length = Buffer.from(new Uint8Array(4));
    length.writeUInt32LE(input.length, 0);
    return Buffer.concat([length, ...input.map(mapper)]);
  }

  serialiseArray(input: Array<Serialiser>) {
    const length = Buffer.from(new Uint8Array(4));
    length.writeUInt32LE(input.length, 0);
    return Buffer.concat([length, ...input.map((i) => i.serialise())]);
  }

  makeString(data: string) {
    const length = Buffer.from(new Uint8Array(4));
    length.writeUInt32LE(data.length, 0);
    return Buffer.concat([length, Buffer.from(data, "utf8")]);
  }
}
