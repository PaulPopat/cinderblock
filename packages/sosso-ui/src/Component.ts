import type { AppFunc, CinderBlockBinary } from "@cinderblock-lang/sosso-runtime";
import type { HtmlModel } from "./HtmlModel.ts";

export abstract class Component extends HTMLElement {
  abstract get binary(): CinderBlockBinary;
  abstract get func(): AppFunc;

  readonly #root: ShadowRoot;

  constructor() {
    super();
    this.#root = this.attachShadow({ mode: "open" });
  }

  #render(node: HtmlModel | string, parent: ShadowRoot | HTMLElement, index: number) {
    const existing = parent.childNodes.item(index);

    if (typeof node === "string") {
      if (existing instanceof Text) {
        if (existing.textContent === node) {
          return;
        }

        existing.textContent = node;
        return;
      }

      const input = document.createTextNode(node);
      parent.replaceChild(input, existing);
      return;
    }

    const next =
      existing instanceof HTMLElement && existing.tagName.toLowerCase() === node._s.toLowerCase() ? existing : document.createElement(node._s);
    for (const att of node.att) {
      if (next.getAttribute(att.key) !== att.value) next.setAttribute(att.key, att.value);
    }

    for (let i = 0; i < node.sub.length; i++) {
      const child = node.sub[i]!;
      this.#render(child, next, i);
    }

    if (next !== existing) parent.replaceChild(next, existing);
  }

  async connectedCallback() {
    const html: HtmlModel = (await this.binary.run(this.func, {})) as any;
    this.#render(html, this.#root, 0);
  }
}
