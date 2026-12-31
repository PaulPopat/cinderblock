import { Serialiser } from "./Serialiser.ts";

export class MetaTag extends Serialiser {
  readonly #key: string;
  readonly #value: string;

  constructor(key: string, value: string) {
    super();
    this.#key = key;
    this.#value = value;
  }

  serialise(): Buffer {
    return Buffer.concat([this.makeString(this.#key), this.makeString(this.#value)]);
  }
}
