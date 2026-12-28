import { test_code } from "#utils";
import { describe, it } from "node:test";

describe("strings", () => {
  it("parses a simple string", test_code('export let main = "Hello World";', {}, "Hello World"));
});
