#!/usr/bin/env node

import { Project } from "#app";
import path from "node:path";

async function main() {
  const maindir = path.resolve(".");
  const [command, ...args] = process.argv.slice(2);
  await new Project(maindir, path.resolve(maindir, ".cinder")).compile();
}

void main();
