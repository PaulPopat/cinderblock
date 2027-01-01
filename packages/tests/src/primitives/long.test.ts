import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("long", () => {
  describe("happy path", () => {
    it("returns a long", test_code("export let main = 123l;", {}, 123));
    it("returns a negative long", test_code("export let main = -123l;", {}, -123));
    it("adds longs together", test_code("export let main = 123l + 321l;", {}, 444));
    it("bottoms out floats which are added", test_code("export let main = 123l + 321.21;", {}, 444));
    it("adds a char to an long", test_code("export let main = 123l + 'a';", {}, 220));
    it("adds a int to an long", test_code("export let main = 123l + 12345678i;", {}, 12345801));
  });

  describe("compiler errors", () => {
    it("fails when adding a string to an long", test_error('export let main = 123l + "Test";', "Invalid Maths", 1, 24));
    it("fails when adding a bool to an long", test_error("export let main = 123l + false;", "Invalid Maths", 1, 24));
  });
});
