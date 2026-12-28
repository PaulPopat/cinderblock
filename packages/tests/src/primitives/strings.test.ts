import { test_code, test_error } from "#utils";
import { describe, it } from "node:test";

describe("strings", () => {
  describe("happy path", () => {
    it("parses a simple string", test_code('export let main = "Hello World";', {}, "Hello World"));
    it("adds to strings together", test_code('export let main = "Hello " + "World";', {}, "Hello World"));
    it("accepts string arguments", test_code('export let main (name: string) = "Hello " + name;', { name: "World" }, "Hello World"));
    it("allows escaped quotes", test_code('export let main = "\\\"Hello World\\\"";', {}, '"Hello World"'));
  });

  describe("compiler errors", () => {
    it("Fails if string does not terminate", test_error('export let main = "Hello World', 'Unexpected symbol of "Hello World', 1, 19));
  });
});
