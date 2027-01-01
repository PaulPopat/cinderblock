import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("int", () => {
  describe("happy path", () => {
    it("returns an int", test_code("export let main = 123i;", {}, 123));
    it("returns a negative int", test_code("export let main = -123i;", {}, -123));
    it("defaults to an int if no i is present", test_code("export let main = 123;", {}, 123));
    it("adds ints together", test_code("export let main = 123i + 321i;", {}, 444));
    it("bottoms out floats which are added", test_code("export let main = 123i + 321.21;", {}, 444));
    it("adds a char to an int", test_code("export let main = 123i + 'a';", {}, 220));
    it("adds a long to an int", test_code("export let main = 123i + 12345678l;", {}, 12345801));
  });

  describe("compiler errors", () => {
    it("fails when adding a string to an int", test_error('export let main = 123i + "Test";', "Invalid Maths", 1, 24));
    it("fails when adding a bool to an int", test_error("export let main = 123i + false;", "Invalid Maths", 1, 24));
  });
});
