import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("doubles", () => {
  describe("happy path", () => {
    it("returns an double", test_code("export let main = 123.123d;", {}, 123.123));
    it("returns a negative double", test_code("export let main = -123.123d;", {}, -123.123));
    it("adds doubles together", test_code("export let main = 123.123d + 321.321d;", {}, 444.444));
    it("allows a double with no decimal place", test_code("export let main = 123d;", {}, 123));
  });

  describe("compiler errors", () => {
    it("fails when adding a string to an double", test_error('export let main = 123d + "Test";', "Invalid Maths", 1, 24));
    it("fails when adding a bool to an double", test_error("export let main = 123d + false;", "Invalid Maths", 1, 24));
  });
});
