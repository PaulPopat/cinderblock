#!/usr/bin/env node

import { Project } from "#app";
import { CinderBlockBinary } from "@cinderblock-lang/sosso-runtime";
import path from "node:path";

async function main() {
  const maindir = path.resolve(".");
  const [command, ...args] = process.argv.slice(2);

  if (command === "test") {
    await new Project(maindir, path.resolve(maindir, ".cinder/tests"), (filename) => filename.endsWith(".cb")).compile();
    const binary = await CinderBlockBinary.FromBinary(path.resolve(maindir, ".cinder", "tests"));
    await binary.exec(command, args);
  } else {
    await new Project(maindir, path.resolve(maindir, ".cinder")).compile();
    if (command) {
      const binary = await CinderBlockBinary.FromBinary(maindir);
      await binary.exec(command, args);
    }
  }
}

void main();
