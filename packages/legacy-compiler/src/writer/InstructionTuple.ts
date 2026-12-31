import { Instruction } from "./Instruction.ts";

export class InstructionTuple extends Instruction {
  readonly #parts: Array<[string, Instruction]>;

  constructor(parts: Array<[string, Instruction]>) {
    super();
    this.#parts = parts;
  }

  serialise(): Buffer {
    return Buffer.concat([
      new Uint8Array([17]),
      this.makeArray(this.#parts, ([name, inst]) => Buffer.concat([this.makeString(name), inst.serialise()])),
    ]);
  }
}
