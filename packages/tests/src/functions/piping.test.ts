import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("piping", () => {
  describe("happy path", () => {
    it(
      "invokes a function",
      test_code(
        `
          let my_func (_s: int) = _s + 2i;
          export let main = { _s = 2i } -> my_func;
        `,
        {},
        4,
      ),
    );

    it(
      "passes all arguments",
      test_code(
        `
          let my_func (_s: int, right: int) = _s + right;
          export let main = { _s = 2i, right = 2i } -> my_func;
        `,
        {},
        4,
      ),
    );
  });

  describe("compiler errors", () => {
    it(
      "does not allow missing arguments",
      test_error(
        `
          let my_func (_s: int, right: int) = _s + right;
          export let main = { _s = 2i } -> my_func;
        `,
        "Missing args",
        3,
        41,
      ),
    );

    it(
      "does not allow invalid arg types",
      test_error(
        `
          let my_func (_s: int) = _s + 2i;
          export let main = { _s = false } -> my_func;
        `,
        "Invalid type",
        3,
        36,
      ),
    );

    it(
      "deep checks type",
      test_error(
        `
          struct input item: int;
          let my_func (_s: input) = _s + 2i;
          export let main = { _s = { item = false } } -> my_func;
        `,
        "Invalid type",
        4,
        45,
      ),
    );
  });
});
