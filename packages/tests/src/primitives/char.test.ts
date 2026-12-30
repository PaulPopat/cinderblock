import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("char", () => {
  describe("happy path", () => {
    it("returns a char", test_code("export let main = 'a';", {}, "a"));
    it("escapes a single quote", test_code("export let main = '\\'';", {}, "'"));
    it("escapes octal codes", test_code("export let main = '\\x41';", {}, "A"));
  });

  describe("compiler errors", () => {
    it("does not allow more than one character", test_error("export let main = 'aa';", "Unexpected symbol of 'a", 1, 19));
    it("does not allow more than one character including octals", test_error("export let main = '\\x41a';", "Only one character allowed", 1, 19));
    it("does not allow more than one character in unicode", test_error("export let main = '𞤫';", /Unexpected symbol of '/, 1, 19));
  });
});
