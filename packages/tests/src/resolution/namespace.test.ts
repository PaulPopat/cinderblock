import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("namespace", () => {
  describe("happy path", () => {
    it(
      "resolves functions in other namespaces with a use statement",
      test_code(
        `
          use test;
          namespace test {
            let hello_world = "Hello World";
          }

          export let main =
            hello_world
          ;
        `,
        {},
        "Hello World",
      ),
    );
  });

  describe("compiler errors", () => {});
});
