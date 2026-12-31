import { Instruction } from "./Instruction.ts";

export class InstructionLiteralNull extends Instruction {
  serialise(): Buffer {
    return Buffer.from(new Uint8Array([11]));
  }
}
