import { spawnSync } from "node:child_process";
import { Inline } from "@cinderblock-lang/sosso-sdk";
import path from "node:path";
import type { TestContext } from "node:test";
import assert from "node:assert";
import { CompilerError } from "@cinderblock-lang/legacy-compiler";

const sdk_path = path.resolve(import.meta.dirname, "../../sosso-sdk");
const exec_path = import.meta.resolve("@cinderblock-lang/sosso-runtime").replace("file://", "");

export function test_code(code: string, args: Record<string, string>, expect: any) {
  return (t: TestContext) => {
    const outdir = path.resolve(import.meta.dirname, "../snapshots", t.fullName).replaceAll(" > ", "/");
    const project = new Inline(code, sdk_path);
    project.compile(path.resolve(outdir, ".cinder"));

    const process = spawnSync(exec_path, ["main", ...Object.entries(args).map(([key, value]) => `--${key}=${JSON.stringify(value)}`)], {
      cwd: outdir,
    });

    if (process.signal) {
      const stderr = process.stderr.toString("utf8");
      throw new Error(`Process failed with ${process.signal}\n${stderr}`);
    }

    const json = process.stdout.toString("utf8");
    const result = JSON.parse(json);

    assert.deepStrictEqual(result, expect);
  };
}

export function test_error(code: string, message: string | RegExp, line: number, character: number) {
  return (t: TestContext) => {
    try {
      const project = new Inline(code, sdk_path);
    } catch (err) {
      if (!(err instanceof CompilerError)) {
        throw new Error("Not instance of a compiler error");
      }

      if (message instanceof RegExp) {
        assert.match(err.compilerMessage, message);
      } else {
        assert.strictEqual(err.compilerMessage, message);
      }

      assert.strictEqual(err.range.from.line, line, "Line is incorrect");
      assert.strictEqual(err.range.from.character, character, "Character is incorrect");
      return;
    }

    throw new Error("Code compiled successfully when it should not");
  };
}
