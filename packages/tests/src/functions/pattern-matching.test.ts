import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("pattern-matching", () => {
  describe("happy path", () => {
    it(
      "matches from top",
      test_code(
        `
          export let main = 123i |
            let (_s: int) = _s,
            let (_s: float) = null,
            let (_s: long) = null
          ;
        `,
        {},
        123,
      ),
    );

    it(
      "matches from bottom",
      test_code(
        `
          export let main = 123i |
            let (_s: float) = null,
            let (_s: long) = null,
            let (_s: int) = _s
          ;
        `,
        {},
        123,
      ),
    );

    it(
      "matches an int",
      test_code(
        `
          export let main = 123i |
            let (_s: int) = _s,
            let (_s: float) = null,
            let (_s: long) = null
          ;
        `,
        {},
        123,
      ),
    );

    it(
      "matches a float",
      test_code(
        `
          export let main = 123f |
            let (_s: int) = null,
            let (_s: float) = _s,
            let (_s: long) = null
          ;
        `,
        {},
        123,
      ),
    );

    it(
      "matches a bool",
      test_code(
        `
          export let main = false |
            let (_s: int) = null,
            let (_s: bool) = _s,
            let (_s: long) = null
          ;
        `,
        {},
        false,
      ),
    );

    it(
      "matches a char",
      test_code(
        `
          export let main = 'a' |
            let (_s: int) = null,
            let (_s: char) = _s,
            let (_s: long) = null
          ;
        `,
        {},
        "a",
      ),
    );

    it(
      "matches a double",
      test_code(
        `
          export let main = 123d |
            let (_s: int) = null,
            let (_s: double) = _s,
            let (_s: long) = null
          ;
        `,
        {},
        123,
      ),
    );

    it(
      "matches a long",
      test_code(
        `
          export let main = 123l |
            let (_s: int) = null,
            let (_s: float) = null,
            let (_s: long) = _s
          ;
        `,
        {},
        123,
      ),
    );

    it(
      "matches a null",
      test_code(
        `
          export let main = null |
            let (_s: int) = null,
            let (_s: float) = null,
            let (_s: null) = "Hello World"
          ;
        `,
        {},
        "Hello World",
      ),
    );

    it(
      "matches a struct",
      test_code(
        `
          export let main = { greeting = "Hello World" } |
            let (_s: int) = null,
            let (_s: float) = null,
            let (_s: struct greeting: string ;) = _s.greeting
          ;
        `,
        {},
        "Hello World",
      ),
    );

    it(
      "matches an intersection",
      test_code(
        `
          struct p1 greeting: string;
          struct p2 another: string;
          export let main = { greeting = "Hello World", another = "test" } |
            let (_s: p1) = null,
            let (_s: p2) = null,
            let (_s: p1 & p2) = _s.greeting
          ;
        `,
        {},
        "Hello World",
      ),
    );

    it(
      "matches from the bottom up",
      test_code(
        `
          struct p1 greeting: string;
          struct p2 another: string;
          export let main = 123i |
            let (_s: int) = null,
            let (_s: int) = _s
          ;
        `,
        {},
        123,
      ),
    );

    it(
      "matches an union",
      test_code(
        `
          struct p1 greeting: string;
          struct p2 another: string;
          export let main = { greeting = "Hello World" } |
            let (_s: p2) = null,
            let (_s: p1 | p2) = "Test Data",
            let (_s: null) = null
          ;
        `,
        {},
        "Test Data",
      ),
    );

    it.skip(
      "matches a function by args",
      test_code(
        `
          export let main = (let (_s: string) = "Hello " + _s) |
            let (_s: (_s: string): string) = "Paul" --> _s,
            let (_s: (_s: int): string) = null,
            let (_s: null) = null
          ;
        `,
        {},
        "Test Data",
      ),
    );
  });

  describe("compiler errors", () => {});
});
