import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("float", () => {
  describe("happy path", () => {
    it("returns an float", test_code("export let main = 123.123f;", {}, 123.123001));
    it("returns a negative float", test_code("export let main = -123.123f;", {}, -123.123001));
    it("defaults to a float when no f is present", test_code("export let main = 123.123;", {}, 123.123001));
    it("adds floats together", test_code("export let main = 123.123f + 321.321f;", {}, 444.444031));
    it("allows a float with no decimal place", test_code("export let main = 123f;", {}, 123));
  });

  describe("compiler errors", () => {
    it("fails when adding a string to an float", test_error('export let main = 123f + "Test";', "Invalid Maths", 1, 24));
    it("fails when adding a bool to an float", test_error("export let main = 123f + false;", "Invalid Maths", 1, 24));
  });
});
