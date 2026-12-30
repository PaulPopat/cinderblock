import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("currying", () => {
  describe("happy path", () => {
    it(
      "performs a simple curry",
      test_code(
        `
          let curry_me (_s: int, right: int) = _s + right;
          let curried = curry_me(right = 2i);
          export let main = 2i --> curried;
        `,
        {},
        4,
      ),
    );
  });

  describe("compiler errors", () => {});
});
