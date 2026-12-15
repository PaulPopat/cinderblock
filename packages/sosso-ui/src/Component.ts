import type { AppFunc, CinderBlockBinary } from "@cinderblock-lang/sosso-runtime";
import type { ComponentResponse } from "./HtmlModel.ts";

export abstract class Component extends HTMLElement {
  abstract get binary(): CinderBlockBinary;
  abstract get func(): AppFunc;

  readonly #root: ShadowRoot;
  #state: any = null;
  #cleanup: Disposable | undefined;

  constructor() {
    super();
    this.#root = this.attachShadow({ mode: "open" });
  }

  async #render(node: ComponentResponse, parent: ShadowRoot | HTMLElement, index: number) {
    const existing = parent.childNodes.item(index);

    if (typeof node === "string" || typeof node === "number") {
      if (existing instanceof Text) {
        if (existing.textContent === node) {
          return;
        }

        existing.textContent = node.toString();
        return;
      }

      const input = document.createTextNode(node.toString());
      if (existing) parent.replaceChild(input, existing);
      else parent.append(input);
      return;
    } else if (typeof node._s === "function") {
      const data = await node._s({ props: Object.fromEntries(node.att.map((a) => [a.key, a.value])), children: node.sub });
      await this.#render(data, parent, index);

      return;
    }

    const next =
      existing instanceof HTMLElement && existing.tagName.toLowerCase() === node._s.toLowerCase() ? existing : document.createElement(node._s);
    for (const att of node.att) {
      const val = att.value;
      if (typeof val === "function") {
        next.addEventListener(att.key, async (event) => {
          const next_state = await val({ type: event.type });
          this.#state = next_state;
          this.#loop();
        });
      } else {
        if (next.getAttribute(att.key) !== val) next.setAttribute(att.key, val);
      }
    }

    for (let i = 0; i < node.sub.length; i++) {
      const child = node.sub[i]!;
      await this.#render(child, next, i);
    }

    if (!existing) parent.append(next);
    else if (next !== existing) parent.replaceChild(next, existing);
  }

  async #loop() {
    if (this.#cleanup) {
      this.#cleanup[Symbol.dispose]();
    }

    const html = await this.binary.run<ComponentResponse>(this.func, { state: this.#state });
    this.#cleanup = html;
    await this.#render(html.result, this.#root, 0);
  }

  connectedCallback() {
    void this.#loop();
  }
}
