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

    it(
      "does not execute, even if all args are fulfilled",
      test_code(
        `
          let curry_me (_s: int, right: int) = _s + right;
          let curried = curry_me(right = 2i, _s = 1i);
          export let main = 2i --> curried;
        `,
        {},
        4,
      ),
    );
  });

  describe("compiler errors", () => {
    it(
      "fails on invalid types",
      test_error(
        `
          let curry_me (_s: int, right: int) = _s + right;
          let curried = curry_me(right = false);
          export let main = 2i --> curried;
        `,
        "Arg right is not compatible",
        3,
        33,
      ),
    );

    it(
      "deep checks type",
      test_error(
        `
          struct input item: string;
          let curry_me (_s: int, right: input) = right;
          let curried = curry_me(right = { item = 1i });
          export let main = 2i --> curried;
        `,
        "Arg right is not compatible",
        4,
        33,
      ),
    );

    it(
      "does not allow bad arg names",
      test_error(
        `
          let curry_me (_s: int, left: int) = _s + left;
          let curried = curry_me(right = 2i, left = 2i);
          export let main = 2i --> curried;
        `,
        "Arg not recognised",
        3,
        42,
      ),
    );
  });
});
