import type { CreateFunc } from "./CreateFunc.ts";
import type { MetaFunc } from "./MetaFunc.ts";
import { Serialiser } from "./Serialiser.ts";

export class WriterApp extends Serialiser {
  readonly #meta_funcs: Array<MetaFunc>;
  readonly #funcs: Array<CreateFunc>;

  constructor(meta_funcs: Array<MetaFunc>, funcs: Array<CreateFunc>) {
    super();
    this.#meta_funcs = meta_funcs;
    this.#funcs = funcs;
  }

  serialise(): Buffer {
    return Buffer.concat([this.serialiseArray(this.#meta_funcs), this.serialiseArray(this.#funcs)]);
  }
}
