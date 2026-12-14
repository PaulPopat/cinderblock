export type AttributeModel = {
  key: string;
  value: string;
};

export type HtmlModel = {
  _s: string;
  att: Array<AttributeModel>;
  sub: Array<HtmlModel | string>;
};
