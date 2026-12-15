export type ComponentFunction = (data: { props: Record<string, unknown>; children: Array<ComponentResponse> }) => Promise<ComponentResponse>;

export type PropModel = {
  key: string;
  value: string;
};

export type ComponentModel = {
  _s: ComponentFunction;
  att: Array<PropModel>;
  sub: Array<ComponentResponse>;
};

export type AttributeModel = {
  key: string;
  value: string | Function;
};

export type HtmlModel = {
  _s: string;
  att: Array<AttributeModel>;
  sub: Array<ComponentResponse>;
};

export type ComponentResponse = HtmlModel | ComponentModel | string | number;
