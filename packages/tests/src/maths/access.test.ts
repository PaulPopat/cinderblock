import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("access", () => {
  describe("happy path", () => {
    it(
      "accesses a property",
      test_code(
        `
          let my_object = { test = 2i };
          export let main = my_object.test;
        `,
        {},
        2,
      ),
    );

    it(
      "accesses a deep property",
      test_code(
        `
          let my_object = { test = { other = 2i } };
          export let main = my_object.test.other;
        `,
        {},
        2,
      ),
    );
  });

  describe("compiler errors", () => {
    it(
      "does not allow accessing bad keys",
      test_error(
        `
          let my_object = { test = 2i };
          export let main = my_object.other;
        `,
        "Could not find property",
        3,
        38,
      ),
    );

    it(
      "does not allow accessing bad keys deeply",
      test_error(
        `
          let my_object = { test = { other = 2i } };
          export let main = my_object.test.something;
        `,
        "Could not find property",
        3,
        43,
      ),
    );
  });
});
