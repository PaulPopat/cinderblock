import type { MetaTag } from "./MetaTag.ts";
import { Serialiser } from "./Serialiser.ts";

export class MetaFunc extends Serialiser {
  readonly #name: string;
  readonly #id: string;
  readonly #tags: Array<MetaTag>;

  constructor(name: string, id: string, tags: Array<MetaTag>) {
    super();
    this.#name = name;
    this.#id = id;
    this.#tags = tags;
  }

  serialise(): Buffer {
    return Buffer.concat([this.makeString(this.#name), this.makeString(this.#id), this.serialiseArray(this.#tags)]);
  }
}
