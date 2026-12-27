import type { Instruction } from "./Instruction.ts";

export type CreateFunc = {
  name: string;
  sides: Array<Instruction>;
  vars: Array<CreateFunc>;
  returns: Instruction;
  no_args: boolean;
  tags: Record<string, string>;
};
