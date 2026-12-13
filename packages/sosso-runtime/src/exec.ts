import { CinderBlockBinary } from "./CinderBlockBinary.ts";
import { parseRunCommand } from "#project";
import assert from "node:assert";

export async function exec(this: CinderBlockBinary, command: string, args: Array<string>) {
  switch (command) {
    case "run": {
      const { letName, parametersObject } = parseRunCommand(args);
      const result = await this.run(letName, parametersObject);
      console.log(JSON.stringify(result, undefined, 2));
      break;
    }
    case "app": {
      if (typeof this.main !== "function") {
        throw new Error("Could not find main func");
      }

      this.main.call(this);
      break;
    }
    case "test": {
      const [testName] = args;
      if (testName) {
        const [test] = this.withTagOf("test", testName);
        if (!test) throw new Error(`Test "${testName}" not found`);

        try {
          const result = await this.run(test, {});
          if (typeof result !== "object" || !result || !("actual" in result) || !("expected" in result)) {
            console.log("Invalid response type");
            throw new Error();
          }

          assert.deepEqual(result.actual, result.expected);

          console.log(`${testName} - PASS`);
        } catch (err) {
          console.log(err);
          console.log(`${testName} - FAILED`);
          process.exit(1);
        }
      } else {
        let totalTests = 0;
        let passingTests = 0;
        for (const test of this.withTag("test")) {
          totalTests += 1;
          const testName = test.tags.test!;
          try {
            const result = await this.run(test, {});
            if (typeof result !== "object" || !result || !("actual" in result) || !("expected" in result)) {
              console.log("Invalid response type");
              throw new Error();
            }

            assert.deepEqual(result.actual, result.expected);

            passingTests += 1;
            console.log(`${testName} - PASS`);
          } catch (err) {
            console.log(err);
            console.log(`${testName} - FAILED`);
          }
        }

        if (totalTests === passingTests) {
          console.log(`All ${totalTests} tests passed!`);
        } else {
          console.log(`${passingTests}/${totalTests} passed. See failing tests above.`);
          process.exit(1);
        }
      }
      break;
    }
  }
}
