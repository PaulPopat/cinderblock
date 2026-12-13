#!/usr/bin/env node

import path from "node:path";
import { fromBinary } from "../src/fromBinary.ts";
import { exec } from "../src/exec.ts";

async function main() {
  const binary = await fromBinary(path.resolve("."));
  const [command, ...args] = process.argv.slice(2);
  exec.call(binary, command!, args);
}

void main();
