#ifndef COIN_SOX3DECMASCRIPTLIBRARYP_H
#define COIN_SOX3DECMASCRIPTLIBRARYP_H

/**************************************************************************\
 * Copyright (c) Kongsberg Oil & Gas Technologies AS
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
\**************************************************************************/

// The part of the language binding which is written in the language, see ISO/IEC
// 19777-1. The result is a function, with an object for the functions from Coin and
// the global object as its arguments. It is in parts because some compilers have a
// limit for the length of a string.
static const char * const so_x3d_ecmascript_library[] = {
R"JS((function (N, global) {
'use strict';
// Objects of the language binding have their state here.
const S = Symbol('state');
const define = (object, name, value) =>
  Object.defineProperty(object, name, { value, writable: true, configurable: true, enumerable: false });
const access = (object, name, get, set) =>
  Object.defineProperty(object, name, { get, set, configurable: true, enumerable: true });

const constants = {};
let numconstants = 0;
const constant = (name) => { constants[name] = ++numconstants; };
('INITIALIZED_EVENT SHUTDOWN_EVENT URL_ERROR CONNECTION_ERROR INITIALIZED_ERROR ' +
 'NOT_STARTED_STATE IN_PROGRESS_STATE COMPLETE_STATE FAILED_STATE ' +
 'initializeOnly inputOnly outputOnly inputOutput').split(' ').forEach(constant);
const events = ['INITIALIZED_EVENT', 'SHUTDOWN_EVENT', 'URL_ERROR', 'CONNECTION_ERROR'];
const states = ['NOT_STARTED_STATE', 'IN_PROGRESS_STATE', 'COMPLETE_STATE', 'FAILED_STATE'];
const accesses = ['initializeOnly', 'inputOnly', 'outputOnly', 'inputOutput'];

// *** Values. The raw value is a number, boolean, string, node or an array of numbers.
const number = (value) => {
  if (typeof value === 'number') return value;
  if (typeof value === 'string' || typeof value === 'boolean') {
    const result = Number(value);
    if (!Number.isNaN(result)) return result;
  }
  throw new TypeError('A number is expected instead of ' + String(value) + '.');
};
// The shortest text which has the same value as a float.
const short = (value) => {
  for (let digits = 6; digits < 10; digits++) {
    const text = Number(value.toPrecision(digits));
    if (Math.fround(text) === Math.fround(value)) return String(text);
  }
  return String(value);
};
const quote = (text) => '"' + text.replace(/[\\"]/g, '\\$&') + '"';
const listen = (value, object, callback) => {
  const ref = value[S].ref;
  if (!ref) throw new TypeError('Only a field of a node can have a callback.');
  const call = typeof object === 'function' ? object : callback;
  if (typeof call !== 'function') throw new TypeError('A function is expected.');
  value[S].ref.callbacks = value[S].ref.callbacks || new Map();
  if (ref.callbacks.has(call)) return;
  const target = typeof object === 'function' ? undefined : object;
  const type = ref.type;
  ref.callbacks.set(call, N.watch(ref.handle, (raw, time) => call.call(target, wrap(type, raw), time)));
  watched.add(ref);
};
const watched = new Set();
// What all fields have.
class X3DField {
  getName() { return this[S].ref ? this[S].ref.name : ''; }
  getType() { return constants[this[S].type]; }
  isReadable() { return !this[S].ref || N.info(this[S].ref.handle)[3]; }
  isWritable() { return !this[S].ref || N.info(this[S].ref.handle)[4]; }
  addFieldCallback(object, callback) { listen(this, object, callback); }
  removeFieldCallback(object, callback) {
    const ref = this[S].ref;
    const call = typeof object === 'function' ? object : callback;
    if (!ref || !ref.callbacks || !ref.callbacks.has(call)) return;
    N.unwatch(ref.callbacks.get(call));
    ref.callbacks.delete(call);
    if (ref.callbacks.size === 0) watched.delete(ref);
  }
  dispose() { this[S].owner = null; this[S].ref = null; }
}

const types = {};
const make = (type, raw, owner, ref) => {
  const object = Object.create(types[type].prototype);
  Object.defineProperty(object, S, { value: { type, raw, owner, ref } });
  return object;
};
// Tells the field a value is from that it has changed.
const changed = (object) => {
  const state = object[S];
  if (state.owner) state.owner(state.raw);
};
const wrap = (type, raw, owner, ref) => types[type].wrap(raw, owner, ref);
const unwrap = (type, value) => types[type].unwrap(value);

const simple = (type, unwrapvalue, text, zero) => {
  constant(type);
  types[type] = { wrap: (raw) => raw, unwrap: unwrapvalue, text, zero: () => zero };
};
simple('SFBool', (value) => Boolean(value), (raw) => raw ? 'TRUE' : 'FALSE', false);
simple('SFInt32', (value) => number(value) | 0, String, 0);
simple('SFFloat', number, short, 0);
simple('SFDouble', number, String, 0);
simple('SFTime', number, String, 0);
simple('SFString', (value) => String(value), quote, '');

// Types which are a list of numbers.
const tuple = (type, names, zero, text, create) => {
  constant(type);
  const size = names.length;
  const constructor = function (...values) {
    if (!new.target) return new constructor(...values);
    Object.defineProperty(this, S, { value: { type, raw: null, owner: null, ref: null } });
    this[S].raw = create ? create(values) : zero.map((value, i) => values[i] === undefined ? value : number(values[i]));
  };
  Object.defineProperty(constructor, 'name', { value: type });
  const prototype = constructor.prototype = Object.create(X3DField.prototype);
  define(prototype, 'constructor', constructor);
  names.forEach((name, i) => {
    const get = function () { return this[S].raw[i]; };
    const set = function (value) { this[S].raw[i] = number(value); changed(this); };
    access(prototype, name, get, set);
    access(prototype, i, get, set);
  });
  define(prototype, 'toString', function () { return this[S].raw.map(text).join(' '); });
  define(prototype, 'equals', function (other) {
    const state = other !== null && typeof other === 'object' && other[S];
    return Boolean(state) && state.type === type && state.raw.every((value, i) => value === this[S].raw[i]);
  });
  define(prototype, Symbol.iterator, function () { return this[S].raw.slice()[Symbol.iterator](); });
  define(prototype, 'length', size);
  types[type] = {
    prototype, zero: () => zero.slice(), text: (raw) => raw.map(text).join(' '),
    wrap: (raw, owner, ref) => make(type, raw, owner, ref),
    unwrap: (value) => {
      const state = value !== null && typeof value === 'object' && value[S];
      if (state && Array.isArray(state.raw) && state.raw.length === size && types[state.type].prototype) return state.raw.slice();
      if (Array.isArray(value) && value.length === size) return value.map(number);
      throw new TypeError('An ' + type + ' is expected instead of ' + String(value) + '.');
    }
  };
  global[type] = constructor;
  return prototype;
};
const methods = (prototype, list) => { for (const name of Object.keys(list)) define(prototype, name, list[name]); };
// An object with the same type and other numbers.
const like = (object, raw) => make(object[S].type, raw, null, null);

const vector = (type, names, text) => {
  const prototype = tuple(type, names, names.map(() => 0), text);
  const other = (value) => unwrap(type, value);
  const scale = function (factor) { return like(this, this[S].raw.map((value) => value * number(factor))); };
  methods(prototype, {
    add(value) { const raw = other(value); return like(this, this[S].raw.map((a, i) => a + raw[i])); },
    subtract(value) { const raw = other(value); return like(this, this[S].raw.map((a, i) => a - raw[i])); },
    multiply: scale,
    multiple: scale,
    divide(value) { return like(this, this[S].raw.map((a) => a / number(value))); },
    dot(value) { const raw = other(value); return this[S].raw.reduce((sum, a, i) => sum + a * raw[i], 0); },
    length() { return Math.hypot(...this[S].raw); },
    negate() { return like(this, this[S].raw.map((a) => -a)); },
    normalize() {
      const length = Math.hypot(...this[S].raw);
      return like(this, this[S].raw.map((a) => length > 0 ? a / length : a));
    }
  });
  return prototype;
};
const cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
for (const [suffix, text] of [['f', short], ['d', String]]) {
  vector('SFVec2' + suffix, ['x', 'y'], text);
  const type = 'SFVec3' + suffix;
  methods(vector(type, ['x', 'y', 'z'], text), {
    cross(value) { return like(this, cross(this[S].raw, unwrap(type, value))); }
  });
  vector('SFVec4' + suffix, ['x', 'y', 'z', 'w'], text);
}

// Hue, saturation and value are from 0 to 1.
const color = {
  setHSV(h, s, v) {
    h = number(h); s = number(s); v = number(v);
    const sector = (h - Math.floor(h)) * 6;
    [5, 3, 1].forEach((offset, i) => {
      const k = (offset + sector) % 6;
      this[S].raw[i] = v - v * s * Math.max(0, Math.min(k, 4 - k, 1));
    });
    changed(this);
  },
  getHSV() {
    const [r, g, b] = this[S].raw;
    const v = Math.max(r, g, b), range = v - Math.min(r, g, b);
    let h = 0;
    if (range > 0) {
      if (v === r) h = (g - b) / range;
      else if (v === g) h = 2 + (b - r) / range;
      else h = 4 + (r - g) / range;
    }
    return [(h < 0 ? h + 6 : h) / 6, v > 0 ? range / v : 0, v];
  }
};
methods(tuple('SFColor', ['r', 'g', 'b'], [0, 0, 0], short), color);
methods(tuple('SFColorRGBA', ['r', 'g', 'b', 'a'], [0, 0, 0, 0], short), color);

// Rotations are calculated with quaternions, x y z w.
const unit = (raw) => { const length = Math.hypot(...raw); return length > 0 ? raw.map((a) => a / length) : raw; };
const toquaternion = ([x, y, z, angle]) => {
  const length = Math.hypot(x, y, z);
  if (!(length > 0)) return [0, 0, 0, 1];
  const s = Math.sin(angle / 2) / length;
  return [x * s, y * s, z * s, Math.cos(angle / 2)];
};
const torotation = (q) => {
  q = unit(q);
  if (q[3] < 0) q = q.map((a) => -a);
  const s = Math.hypot(q[0], q[1], q[2]);
  return s < 1e-12 ? [0, 0, 1, 0] : [q[0] / s, q[1] / s, q[2] / s, 2 * Math.atan2(s, q[3])];
};
// The rotation b, and then a.
const product = (a, b) => [
  a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1],
  a[3] * b[1] + a[1] * b[3] + a[2] * b[0] - a[0] * b[2],
  a[3] * b[2] + a[2] * b[3] + a[0] * b[1] - a[1] * b[0],
  a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2]];
const isvector = (value) => {
  const state = value !== null && typeof value === 'object' && value[S];
  return Boolean(state) && (state.type === 'SFVec3f' || state.type === 'SFVec3d');
};
methods(tuple('SFRotation', ['x', 'y', 'z', 'angle'], [0, 1, 0, 0], short, (values) => {
  if (!isvector(values[0])) return [0, 1, 0, 0].map((value, i) => values[i] === undefined ? value : number(values[i]));
  const from = unwrap('SFVec3f', values[0]);
  if (!isvector(values[1])) return [...from, values[1] === undefined ? 0 : number(values[1])];
  const a = unit(from), b = unit(unwrap('SFVec3f', values[1]));
  const cos = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
  if (cos < -1 + 1e-12) {
    // Any axis which is not in this direction.
    return [...unit(cross(a, Math.abs(a[0]) < 0.9 ? [1, 0, 0] : [0, 1, 0])), Math.PI];
  }
  return torotation([...cross(a, b), 1 + cos]);
}), {
  getAxis() { return make('SFVec3f', this[S].raw.slice(0, 3), null, null); },
  setAxis(axis) {
    const raw = unwrap('SFVec3f', axis);
    for (let i = 0; i < 3; i++) this[S].raw[i] = raw[i];
    changed(this);
  },
  inverse() { const [x, y, z, angle] = this[S].raw; return like(this, [x, y, z, -angle]); },
  // As for matrices, this rotation is done first.
  multiply(value) { return like(this, torotation(product(toquaternion(unwrap('SFRotation', value)), toquaternion(this[S].raw)))); },
  multiVec(value) {
    const q = toquaternion(this[S].raw), v = unwrap('SFVec3f', value);
    const result = product(product(q, [...v, 0]), [-q[0], -q[1], -q[2], q[3]]);
    return make(value[S] ? value[S].type : 'SFVec3f', result.slice(0, 3), null, null);
  },
  multVec(value) { return this.multiVec(value); }, // the name in VRML97
  slerp(value, t) {
    t = number(t);
    if (t <= 0) return like(this, this[S].raw.slice());
    const raw = unwrap('SFRotation', value);
    if (t >= 1) return like(this, raw);
    const a = toquaternion(this[S].raw);
    let b = toquaternion(raw), cos = a.reduce((sum, x, i) => sum + x * b[i], 0);
    if (cos < 0) { b = b.map((x) => -x); cos = -cos; }
    const angle = Math.acos(Math.min(cos, 1)), sin = Math.sin(angle);
    const fa = sin > 1e-6 ? Math.sin((1 - t) * angle) / sin : 1 - t, fb = sin > 1e-6 ? Math.sin(t * angle) / sin : t;
    return like(this, torotation(a.map((x, i) => x * fa + b[i] * fb)));
  }
});

// *** Matrices.
const matrix = (type, size, fieldtypes) => {
  fieldtypes.forEach(constant);
)JS",
R"JS(  const count = size * size, identity = [];
  for (let i = 0; i < count; i++) identity.push(i % (size + 1) === 0 ? 1 : 0);
  const constructor = function (...values) {
    if (!new.target) return new constructor(...values);
    Object.defineProperty(this, S, { value: { type: fieldtypes[0], raw: null, owner: null, ref: null } });
    this[S].raw = identity.map((value, i) => values[i] === undefined ? value : number(values[i]));
  };
  Object.defineProperty(constructor, 'name', { value: type });
  const prototype = constructor.prototype = Object.create(X3DField.prototype);
  define(prototype, 'constructor', constructor);
  for (let i = 0; i < count; i++) {
    // Both m[row][column] and the index of an element can be used.
    access(prototype, i, i >= size ? function () { return this[S].raw[i]; } : function () {
      const object = this, row = {};
      for (let j = 0; j < size; j++) {
        access(row, j, () => object[S].raw[i * size + j], (value) => {
          object[S].raw[i * size + j] = number(value);
          changed(object);
        });
      }
      define(row, 'length', size);
      define(row, 'valueOf', () => object[S].raw[i]);
      define(row, 'toString', () => String(object[S].raw[i]));
      return row;
    }, function (value) { this[S].raw[i] = number(value); changed(this); });
  }
  const create = (raw) => {
    const object = new constructor();
    object[S].raw = raw;
    return object;
  };
  const get = (value) => {
    const raw = value !== null && typeof value === 'object' && (value[S] ? value[S].raw : value);
    if (!Array.isArray(raw) || raw.length !== count) throw new TypeError('An ' + type + ' is expected.');
    return raw.slice().map(number);
  };
  const multiply = (a, b) => identity.map((unused, i) => {
    let sum = 0;
    for (let k = 0; k < size; k++) sum += a[(i - i % size) + k] * b[k * size + i % size];
    return sum;
  });
  const invert = (m) => {
    // Gauss-Jordan elimination
    const a = m.slice(), result = identity.slice();
    for (let c = 0; c < size; c++) {
      let pivot = c;
      for (let r = c + 1; r < size; r++) if (Math.abs(a[r * size + c]) > Math.abs(a[pivot * size + c])) pivot = r;
      const value = a[pivot * size + c];
      if (value === 0 || Number.isNaN(value)) throw new RangeError('The matrix has no inverse.');
      for (const list of [a, result]) {
        for (let k = 0; k < size; k++) {
          const other = list[c * size + k];
          list[c * size + k] = list[pivot * size + k] / value;
          if (pivot !== c) list[pivot * size + k] = other;
        }
      }
      for (let r = 0; r < size; r++) {
        const factor = a[r * size + c];
        if (r === c || factor === 0) continue;
        for (const list of [a, result]) for (let k = 0; k < size; k++) list[r * size + k] -= factor * list[c * size + k];
      }
    }
    return result;
  };
  const point = size - 1, vectortype = 'SFVec' + point + 'f';
  const vectorof = (value, raw) => {
    const w = raw[point];
    return make(value[S] ? value[S].type : vectortype, raw.slice(0, point).map((x) => w !== 0 && w !== 1 ? x / w : x), null, null);
  };
  methods(prototype, {
    setTransform(translation, rotation, scale, orientation, center) {
      const part = (value, unwrapped) => value === undefined || value === null ? null : unwrap(unwrapped, value);
      const angle = (value) => {
        // In two dimensions, the axis of a rotation is z.
        if (value === undefined || value === null) return null;
        return [0, 0, 1, isvector(value) ? value[S].raw[2] : number(value)];
      };
      const flat = (value, z) => { const raw = part(value, 'SFVec2f'); return raw && [...raw, z]; };
      if (size === 4) {
        this[S].raw = N.setTransform(part(translation, 'SFVec3f'), part(rotation, 'SFRotation'), part(scale, 'SFVec3f'),
                                     part(orientation, 'SFRotation'), part(center, 'SFVec3f'));
      }
      else {
        const m = N.setTransform(flat(translation, 0), angle(rotation), flat(scale, 1), angle(orientation), flat(center, 0));
        this[S].raw = [m[0], m[1], 0, m[4], m[5], 0, m[12], m[13], 1];
      }
      changed(this);
    },
    getTransform(translation, rotation, scale) {
      const m = this[S].raw;
      const parts = N.getTransform(size === 4 ? m : [m[0], m[1], 0, 0, m[3], m[4], 0, 0, 0, 0, 1, 0, m[6], m[7], 0, 1]);
      if (size === 3) parts[1] = [0, 0, parts[1][2] < 0 ? -parts[1][3] : parts[1][3]];
      [translation, rotation, scale].forEach((object, i) => {
        if (object === undefined || object === null) return;
        if (!object[S]) throw new TypeError('An object for the result is expected.');
        for (let j = 0; j < object[S].raw.length; j++) object[S].raw[j] = parts[i][j];
        changed(object);
      });
    },
    inverse() { return create(invert(this[S].raw)); },
    transpose() { return create(identity.map((unused, i) => this[S].raw[(i % size) * size + (i - i % size) / size])); },
    multLeft(value) { return create(multiply(get(value), this[S].raw)); },
    multRight(value) { return create(multiply(this[S].raw, get(value))); },
    multVecMatrix(value) {
      const v = [...unwrap(vectortype, value), 1], m = this[S].raw;
      return vectorof(value, v.map((unused, c) => v.reduce((sum, x, r) => sum + x * m[r * size + c], 0)));
    },
    multMatrixVec(value) {
      const v = [...unwrap(vectortype, value), 1], m = this[S].raw;
      return vectorof(value, v.map((unused, r) => v.reduce((sum, x, c) => sum + x * m[r * size + c], 0)));
    },
    toString() { return types[this[S].type].text(this[S].raw); }
  });
  global[type] = constructor;
  for (const fieldtype of fieldtypes) {
    const text = fieldtype.endsWith('f') ? short : String;
    types[fieldtype] = {
      prototype, zero: () => identity.slice(), text: (raw) => raw.map(text).join(' '), unwrap: get,
      wrap: (raw, owner, ref) => make(fieldtype, raw, owner, ref)
    };
    global[fieldtype] = constructor;
  }
};
matrix('X3DMatrix3', 3, ['SFMatrix3f', 'SFMatrix3d']);
matrix('X3DMatrix4', 4, ['SFMatrix4f', 'SFMatrix4d']);
// *** Images. The raw value is [width, height, components, pixels].
constant('SFImage');
const SFImage = function (width, height, comp, array) {
  if (!new.target) return new SFImage(width, height, comp, array);
  const raw = [width, height, comp].map((value) => value === undefined ? 0 : number(value) | 0);
  raw.push(array === undefined ? [] : unwrap('MFInt32', array));
  Object.defineProperty(this, S, { value: { type: 'SFImage', raw, owner: null, ref: null } });
};
SFImage.prototype = Object.create(X3DField.prototype);
define(SFImage.prototype, 'constructor', SFImage);
['width', 'height', 'comp'].forEach((name, i) => access(SFImage.prototype, name,
  function () { return this[S].raw[i]; }, function (value) { this[S].raw[i] = number(value) | 0; changed(this); }));
access(SFImage.prototype, 'array', function () {
  return list('MFInt32', local(this[S].raw[3], () => changed(this)));
}, function (value) { this[S].raw[3] = unwrap('MFInt32', value); changed(this); });
define(SFImage.prototype, 'toString', function () { return types.SFImage.text(this[S].raw); });
types.SFImage = {
  prototype: SFImage.prototype, zero: () => [0, 0, 0, []],
  text: (raw) => [...raw.slice(0, 3), ...raw[3].map((value) => '0x' + (value >>> 0).toString(16))].join(' '),
  wrap: (raw, owner, ref) => make('SFImage', raw, owner, ref),
  unwrap: (value) => {
    if (!value || !value[S] || value[S].type !== 'SFImage') throw new TypeError('An SFImage is expected.');
    return [...value[S].raw.slice(0, 3), value[S].raw[3].slice()];
  }
};
global.SFImage = SFImage;

// *** Nodes.
constant('SFNode');
const nodes = new Map(); // wrappers which are still used, by address
let numnodes = 0;
let own = null;          // the script
class SFNode extends X3DField {
  getNodeName() { return N.typeName(this[S].context, this[S].handle); }
  getNodeTypeName() { return N.typeName(this[S].context, this[S].handle); }
  getNodeType() { return N.nodeTypes(this[S].context, this[S].handle).map((name) => constants[name]).filter((x) => x); }
  getFieldDefinitions() { return definitions(N.fields(this[S].context, this[S].handle)); }
  toVRMLString() { return write(this, false); }
  toXMLString() { return write(this, true); }
  toString() { return write(this, false); }
  equals(other) { return other !== null && typeof other === 'object' && Boolean(other[S]) && other[S].key === this[S].key; }
  // The state is shared by all who have the node.
  dispose() { }
}
const nodefield = (state, name) => {
  let ref = state.fields.get(name);
  if (ref === undefined) {
    const handle = N.field(state.context, state.handle, name);
    ref = handle ? { handle, name, type: N.info(handle)[1], context: state.context } : null;
    state.fields.set(name, ref);
  }
  return ref;
};
const nodehandler = {
  get(target, name, receiver) {
    if (typeof name === 'symbol' || name in target) return Reflect.get(target, name, receiver);
    const ref = nodefield(target[S], name);
    return ref ? read(ref) : undefined;
  },
  set(target, name, value) {
    const ref = typeof name === 'symbol' ? null : nodefield(target[S], name);
    if (!ref) throw new TypeError(N.typeName(target[S].context, target[S].handle) + ' has no field "' + String(name) + '".');
    assign(ref, value);
    return true;
  },
  has(target, name) { return name in target || (typeof name === 'string' && nodefield(target[S], name) !== null); },
  ownKeys(target) { return [S, ...N.fields(target[S].context, target[S].handle).map((field) => field[0])]; },
  getOwnPropertyDescriptor(target, name) {
    if (typeof name === 'symbol') return Object.getOwnPropertyDescriptor(target, name);
    const ref = nodefield(target[S], name);
    return ref ? { value: read(ref), writable: true, enumerable: true, configurable: true } : undefined;
  }
};
const node = (handle, context) => {
  if (!handle) return null;
  const key = N.key(handle);
  if (own && own[S].key === key) return own;
  const known = nodes.get(key);
  const found = known && known.deref();
  if (found && found[S].context === (context || self)) return found;
  const target = Object.create(SFNode.prototype);
  Object.defineProperty(target, S, { value: { type: 'SFNode', handle, key, context: context || self, fields: new Map() }, configurable: true });
  const result = new Proxy(target, nodehandler);
  nodes.set(key, new WeakRef(result));
  if (++numnodes % 1000 === 0) nodes.forEach((ref, other) => { if (!ref.deref()) nodes.delete(other); });
  return result;
};
const nodehandle = (value) => {
  if (value === null || value === undefined) return null;
  if (typeof value === 'object' && value[S] && value[S].type === 'SFNode' && value[S].handle) return value[S].handle;
  throw new TypeError('A node is expected.');
};
global.SFNode = function (text) {
  // This is from VRML97.
  const scene = global.Browser.createX3DFromString(String(text));
  return scene.rootNodes.length > 0 ? scene.rootNodes[0] : null;
};
global.SFNode.prototype = SFNode.prototype;
types.SFNode = {
  wrap: (raw) => node(raw), unwrap: nodehandle, zero: () => null, text: (raw) => raw ? write(node(raw), false) : 'NULL'
};

// *** Lists. What they contain is either here or in a field.
const LIMIT = 1 << 24;
const local = (raw, change) => ({
  length: () => raw.length,
  at: (i) => raw[i],
  put: (i, value) => { raw[i] = value; if (change) change(); },
  resize: (size, zero) => {
    while (raw.length < size) raw.push(zero());
    raw.length = size;
    if (change) change();
  },
  all: () => raw.slice(),
  set: (values) => { raw.splice(0, raw.length, ...values); if (change) change(); }
});
const remote = (handle) => ({
  length: () => N.length(handle),
  at: (i) => N.at(handle, i),
  put: (i, value) => N.put(handle, i, value),
  resize: (size, zero) => {
    const old = N.length(handle);
    N.resize(handle, size);
    for (let i = old; i < size; i++) N.put(handle, i, zero());
  },
  all: () => N.get(handle),
)JS",
R"JS(  set: (values) => N.set(handle, values)
});
const index = (name) => typeof name === 'string' && /^(0|[1-9][0-9]*)$/.test(name) ? Number(name) : -1;
const listhandler = {
  get(target, name, receiver) {
    const i = index(name);
    if (i < 0) return Reflect.get(target, name, receiver);
    const state = target[S];
    if (i >= state.store.length()) return undefined;
    if (state.type === 'MFNode') return node(state.store.at(i), state.context);
    return wrap(state.type.replace('MF', 'SF'), state.store.at(i), (raw) => state.store.put(i, raw), null);
  },
  set(target, name, value, receiver) {
    const i = index(name);
    if (i < 0) return Reflect.set(target, name, value, target);
    if (i >= LIMIT) throw new RangeError('The list is too long.');
    const state = target[S];
    const type = types[state.type.replace('MF', 'SF')];
    const raw = type.unwrap(value);
    if (i > state.store.length()) state.store.resize(i, type.zero);
    state.store.put(i, raw);
    return true;
  },
  has(target, name) { const i = index(name); return i < 0 ? name in target : i < target[S].store.length(); },
  deleteProperty(target, name) { return index(name) < 0 && Reflect.deleteProperty(target, name); },
  ownKeys(target) { return [...Array(target[S].store.length()).keys()].map(String).concat(Reflect.ownKeys(target)); },
  getOwnPropertyDescriptor(target, name) {
    const i = index(name);
    if (i < 0) return Reflect.getOwnPropertyDescriptor(target, name);
    if (i >= target[S].store.length()) return undefined;
    return { value: this.get(target, name, target), writable: true, enumerable: true, configurable: true };
  }
};
const list = (type, store, ref, context) => {
  const target = Object.create(types[type].prototype);
  Object.defineProperty(target, S, { value: { type, store, ref, owner: null, context: ref ? ref.context : context }, configurable: true });
  return new Proxy(target, listhandler);
};
const arraymethods = ('at concat every filter find findIndex forEach includes indexOf join lastIndexOf map reduce ' +
                      'reduceRight slice some entries keys values').split(' ');
const editmethods = 'push pop shift unshift splice reverse sort fill'.split(' ');
for (const name of ['Bool', 'Int32', 'Float', 'Double', 'Time', 'String', 'Vec2f', 'Vec2d', 'Vec3f', 'Vec3d', 'Vec4f', 'Vec4d',
                    'Color', 'ColorRGBA', 'Rotation', 'Matrix3f', 'Matrix3d', 'Matrix4f', 'Matrix4d', 'Image', 'Node']) {
  const type = 'MF' + name, element = types['SF' + name];
  constant(type);
  const constructor = function (...values) {
    if (!new.target) return new constructor(...values);
    if (values.length === 1 && Array.isArray(values[0])) values = values[0];
    return list(type, local(values.map(element.unwrap)));
  };
  Object.defineProperty(constructor, 'name', { value: type });
  const prototype = constructor.prototype = Object.create(X3DField.prototype);
  define(prototype, 'constructor', constructor);
  access(prototype, 'length', function () { return this[S].store.length(); }, function (value) {
    const size = number(value);
    if (!(size >= 0 && size <= LIMIT) || size !== Math.floor(size)) throw new RangeError('This is not a length.');
    this[S].store.resize(size, element.zero);
  });
  Object.defineProperty(prototype, 'length', { enumerable: false });
  const values = (object) => object[S].store.all().map((raw) => type === 'MFNode' ? node(raw, object[S].context) : element.wrap(raw));
  for (const method of arraymethods) define(prototype, method, function (...args) { return values(this)[method](...args); });
  for (const method of editmethods) {
    define(prototype, method, function (...args) {
      const copy = values(this), result = copy[method](...args);
      this[S].store.set(copy.map(element.unwrap));
      return result === copy ? this : result;
    });
  }
  define(prototype, Symbol.iterator, function () { return values(this)[Symbol.iterator](); });
  define(prototype, 'toString', function () { return types[type].text(this[S].store.all()); });
  define(prototype, 'equals', function (other) {
    return Boolean(other) && Boolean(other[S]) && other[S].type === type && String(other) === String(this);
  });
  types[type] = {
    prototype, zero: () => [], text: (raw) => '[ ' + raw.map((value) => element.text(value)).join(', ') + ' ]',
    wrap: (raw, owner, ref) => list(type, ref ? remote(ref.handle) : local(raw), ref),
    unwrap: (value) => {
      if (value !== null && typeof value === 'object') {
        if (value[S] && value[S].type === type) return value[S].store.all();
        if (Array.isArray(value) || (value[S] && value[S].store)) return Array.from(value, element.unwrap);
      }
      // A single value can be used for a list, as in files.
      return [element.unwrap(value)];
    }
  };
  global[type] = constructor;
}

// *** Fields of nodes.
const read = (ref) => {
  if (ref.type.startsWith('MF')) return N.info(ref.handle)[3] ? list(ref.type, remote(ref.handle), ref) : undefined;
  const raw = N.get(ref.handle);
  if (raw === undefined) return undefined;
  if (ref.type === 'SFNode') return node(raw, ref.context);
  return wrap(ref.type, raw, (value) => N.set(ref.handle, value), ref);
};
const assign = (ref, value) => N.set(ref.handle, unwrap(ref.type, value));

// *** Lists which can not be changed.
const array = (name, values) => {
  const result = values.slice();
  Object.defineProperty(result, Symbol.toStringTag, { value: name });
  return Object.freeze(result);
};
const record = (name, values) => {
  const result = {};
  define(result, 'toString', () => name + ' ' + Object.keys(values).map((key) => key + ' ' + String(values[key])).join(' '));
  define(result, 'dispose', () => { });
  return Object.freeze(Object.assign(result, values));
};
const definitions = (fields) => array('FieldDefinitionArray', fields.map(([name, type, accesstype]) =>
  record('X3DFieldDefinition', { name, accessType: constants[accesses[accesstype]], dataType: constants[type] })));

// *** Writing a node, without the values which are the default.
const escape = (text) => text.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/'/g, '&apos;');
const defaults = new Map();
const write = (first, xml) => {
  const written = new Map();
  let numnames = 0;
  // Nodes which are used again need a name.
  const count = new Map();
  const visit = (object) => {
    const key = object[S].key, before = count.get(key) || 0;
    count.set(key, before + 1);
    if (before > 0) return;
    for (const [name, type, accesstype] of N.fields(object[S].context, object[S].handle)) {
      if (!type.endsWith('Node') || accesstype === 1 || accesstype === 2) continue;
      const value = object[name];
      for (const child of type === 'SFNode' ? [value] : value) if (child) visit(child);
    }
  };
  visit(first);
  const one = (object, indent, container) => {
    const state = object[S], type = N.typeName(state.context, state.handle);
    const isproto = N.isInstance(state.context, state.handle);
    const field = xml && container ? " containerField='" + container + "'" : '';
    if (written.has(state.key)) {
      const name = written.get(state.key);
      return xml ? indent + '<' + (isproto ? 'ProtoInstance' : type) + " USE='" + name + "'" + field + '/>\n' : 'USE ' + name;
    }
    let name = N.nodeName(state.context, state.handle);
    if (!name && count.get(state.key) > 1) name = '_' + ++numnames;
    written.set(state.key, name);
    if (!isproto && !defaults.has(type)) {
      defaults.set(type, new Map());
      const fresh = node(N.create(state.context, type));
      if (fresh) {
        for (const [other, othertype, accesstype] of N.fields(state.context, fresh[S].handle)) {
          if (accesstype !== 1 && accesstype !== 2 && !othertype.endsWith('Node')) {
            defaults.get(type).set(other, types[othertype].text(N.get(nodefield(fresh[S], other).handle)));
          }
        }
      }
    }
    const inner = indent + '  ';
    let attributes = '', content = '';
    const builtin = isproto ? new Set() : defaults.get(type);
    for (const [other, othertype, accesstype] of N.fields(state.context, state.handle)) {
      const declared = !isproto && !builtin.has(other) && type === 'Script' && !N.isBuiltin(type, other);
      if (declared && xml) content += inner + "<field name='" + other + "' type='" + othertype + "' accessType='" + accesses[accesstype] + "'";
      if (accesstype === 1 || accesstype === 2) {
        if (declared) content += xml ? '/>\n' : inner + accesses[accesstype] + ' ' + othertype + ' ' + other + '\n';
        continue;
      }
      const start = declared && !xml ? accesses[accesstype] + ' ' + othertype + ' ' : '';
      if (othertype.endsWith('Node')) {
        const value = object[other];
        const children = (othertype === 'SFNode' ? [value] : [...value]).filter((child) => child);
        if (!xml && othertype === 'SFNode' && (children.length > 0 || declared)) {
          content += inner + start + other + ' ' + (children.length > 0 ? one(children[0], inner) : 'NULL') + '\n';
        }
        else if (!xml && (children.length > 0 || declared)) {
          content += inner + start + other + ' [\n' + children.map((child) => inner + '  ' + one(child, inner + '  ') + '\n').join('') + inner + ']\n';
        }
        else if (xml && (declared || isproto)) {
          if (isproto && children.length > 0) content += inner + "<fieldValue name='" + other + "'";
          if (declared || children.length > 0) {
            content += children.length > 0 ? '>\n' + children.map((child) => one(child, inner + '  ')).join('') +
              inner + (isproto ? '</fieldValue>\n' : '</field>\n') : '/>\n';
          }
        }
        else if (xml) content += children.map((child) => one(child, inner, other)).join('');
        continue;
      }
      const text = types[othertype].text(N.get(nodefield(state, other).handle));
      if (!declared && builtin.get && builtin.get(other) === text) continue;
      if (!xml) content += inner + start + other + ' ' + text + '\n';
      else {
        // Strings have no quotes, and lists no brackets.
        let value = othertype === 'SFString' ? N.get(nodefield(state, other).handle) : text;
        if (othertype.startsWith('MF')) value = text.slice(2, -2);
        if (othertype.endsWith('Bool')) value = value.toLowerCase();
        value = "='" + escape(value) + "'";
        if (declared) content += ' value' + value + '/>\n';
        else if (isproto) content += inner + "<fieldValue name='" + other + "' value" + value + '/>\n';
        else attributes += ' ' + other + value;
      }
    }
    if (!xml) return (name ? 'DEF ' + name + ' ' : '') + type + ' {' + (content ? '\n' + content + indent : ' ') + '}';
    const element = isproto ? 'ProtoInstance' : type;
    return indent + '<' + element + (name ? " DEF='" + name + "'" : '') + (isproto ? " name='" + type + "'" : '') + field + attributes +
      (content ? '>\n' + content + indent + '</' + element + '>\n' : '/>\n');
  };
  return one(first, '');
};
// *** Scenes, prototypes and routes.
const route = (handle, context) => {
  const [source, sourceField, destination, destinationField] = N.routeInfo(handle);
  const result = record('X3DRoute', { sourceNode: node(source, context), sourceField,
                                      destinationNode: node(destination, context), destinationField });
  handles.set(result, handle);
  return result;
};
const handles = new WeakMap(); // of routes and prototypes
const prototype = (handle, context) => {
  if (!handle) return null;
  const [name, isextern, urls, , fields] = N.protoInfo(handle);
  const result = { name, fields: definitions(fields), isExternProto: isextern };
  define(result, 'newInstance', () => node(N.newInstance(context, handle), context));
  define(result, 'dispose', () => { });
  define(result, 'toString', () => (isextern ? 'EXTERNPROTO ' : 'PROTO ') + name);
  if (isextern) {
    result.urls = types.MFString.wrap(urls);
    access(result, 'loadState', () => constants[states[N.protoInfo(handle)[3]]]);
    define(result, 'loadNow', () => { N.loadProto(context, handle); });
  }
  handles.set(result, handle);
  return Object.freeze(result);
};
)JS",
R"JS(const protohandle = (value) => {
  const handle = value !== null && typeof value === 'object' && handles.get(value);
  if (!handle) throw new TypeError('A prototype is expected.');
  return handle;
};
const profile = (name) => record('ProfileInfo', { name, title: name, providerURL: '', components: array('ComponentInfoArray', []) });
const component = (name, level) => record('ComponentInfo', { name, level, title: name, providerURL: '' });
const need = (value, what) => {
  if (!value) throw new Error(what);
  return value;
};
class X3DExecutionContext {
  get specificationVersion() { return N.get2(this[S], 'version'); }
  get encoding() { return N.get2(this[S], 'encoding'); }
  get worldURL() { return N.get2(this[S], 'url'); }
  get profile() { return profile(N.get2(this[S], 'profile')); }
  get components() { return array('ComponentInfoArray', N.get2(this[S], 'components').map((x) => component(...x))); }
  get units() {
    return array('UnitInfoArray', N.get2(this[S], 'units').map(([category, name, conversionFactor]) =>
      record('UnitInfo', { category, name, conversionFactor })));
  }
  get rootNodes() {
    const context = this[S];
    const store = {
      length: () => N.roots(context).length,
      at: (i) => N.roots(context)[i],
      all: () => N.roots(context),
      set: (values) => N.setRoots(context, values),
      put: (i, value) => { const all = N.roots(context); all[i] = value; N.setRoots(context, all); },
      resize: (size) => N.setRoots(context, N.roots(context).slice(0, size))
    };
    return list('MFNode', store, null, context);
  }
  set rootNodes(value) { N.setRoots(this[S], unwrap('MFNode', value)); }
  addRootNode(value) { this.rootNodes.push(value); }
  removeRootNode(value) { N.setRoots(this[S], N.roots(this[S]).filter((other) => N.key(other) !== value[S].key)); }
  get protos() { return array('ProtoDeclarationArray', N.protos(this[S], false).map((x) => prototype(x, this[S]))); }
  get externprotos() { return array('ExternProtoDeclarationArray', N.protos(this[S], true).map((x) => prototype(x, this[S]))); }
  get routes() { return array('RouteArray', N.routes(this[S]).map((x) => route(x, this[S]))); }
  addRoute(source, sourcefield, destination, destinationfield) {
    return route(N.addRoute(this[S], nodehandle(source), String(sourcefield), nodehandle(destination), String(destinationfield)), this[S]);
  }
  deleteRoute(value, sourcefield, destination, destinationfield) {
    let handle = value !== null && typeof value === 'object' && handles.get(value);
    if (!handle && value && value[S]) {
      const found = this.routes.find((x) => value.equals(x.sourceNode) && x.sourceField === sourcefield &&
                                            destination.equals(x.destinationNode) && x.destinationField === destinationfield);
      handle = found && handles.get(found);
    }
    if (!handle || !N.deleteRoute(this[S], handle)) throw new Error('There is no such route.');
  }
  createNode(name) { return node(need(N.create(this[S], String(name)), 'There is no node type "' + name + '".'), this[S]); }
  createProto(name) { return node(need(N.createProto(this[S], String(name)), 'There is no prototype "' + name + '".'), this[S]); }
  getNamedNode(name) { return node(need(N.named(this[S], String(name)), 'There is no node "' + name + '".'), this[S]); }
  getNode(name) { return this.getNamedNode(name); }
  updateNamedNode(name, value) { N.setNamed(this[S], String(name), need(nodehandle(value), 'A node is expected.')); }
  removeNamedNode(name) { N.setNamed(this[S], String(name), null); }
  getImportedNode(name) { return node(need(N.imported(this[S], String(name)), 'There is no imported node "' + name + '".'), this[S]); }
  updateImportedNode(inline, exported, name) {
    need(N.setImported(this[S], nodehandle(inline), String(exported), String(name === undefined ? exported : name)), 'An Inline node is expected.');
  }
  removeImportedNode(name) { N.setImported(this[S], null, '', String(name)); }
  getProtoDeclaration(name) { return need(prototype(N.proto(this[S], String(name), false), this[S]), 'There is no prototype "' + name + '".'); }
  updateProtoDeclaration(name, value) { N.setProto(this[S], String(name), protohandle(value)); }
  removeProtoDeclaration(name) { N.removeProto(this[S], String(name), false); }
  getExternProtoDeclaration(name) { return need(prototype(N.proto(this[S], String(name), true), this[S]), 'There is no prototype "' + name + '".'); }
  updateExternProtoDeclaration(name, value) { N.setProto(this[S], String(name), protohandle(value)); }
  removeExternProtoDeclaration(name) { N.removeProto(this[S], String(name), true); }
  equals(other) { return other !== null && typeof other === 'object' && Boolean(other[S]) && N.sameContext(this[S], other[S]); }
  dispose() { }
  toString() { return '[object ' + (this instanceof X3DScene ? 'X3DScene' : 'X3DExecutionContext') + ']'; }
}
class X3DScene extends X3DExecutionContext {
  setMetaData(name, value) {
    if (value === undefined || value === null) N.removeMeta(this[S], String(name));
    else N.setMeta(this[S], String(name), String(value));
  }
  getMetaData(name) {
    const all = N.get2(this[S], 'meta');
    if (name === undefined) return array('MetaDataArray', all.map(([key]) => key));
    const found = all.find(([key]) => key === String(name));
    return found ? found[1] : null;
  }
  getExportedNode(name) { return node(need(N.exported(this[S], String(name)), 'There is no exported node "' + name + '".'), this[S]); }
  updateExportedNode(name, value) { N.setExported(this[S], String(name), need(nodehandle(value), 'A node is expected.')); }
  removeExportedNode(name) { N.setExported(this[S], String(name), null); }
}
const context = (handle) => {
  if (!handle) return null;
  const result = Object.create(N.get2(handle, 'isproto') ? X3DExecutionContext.prototype : X3DScene.prototype);
  Object.defineProperty(result, S, { value: handle });
  return result;
};
const self = N.context();
Object.assign(global, { X3DField, X3DExecutionContext, X3DScene });

// *** Browser.
const strings = (value) => value === undefined || value === null ? [] : unwrap('MFString', value);
const listeners = new Map();
const find = (name) => typeof name === 'function' ? name : (/^[\p{ID_Start}$_][\p{ID_Continue}$]*$/u.test(name) &&
                       (0, eval)('typeof ' + name + ' === "function" ? ' + name + ' : null')) || null;
const print = (...values) => N.print(values.map(String).join(' '));
const println = (...values) => N.print(values.map(String).join(' ') + '\n');
const browser = {
  get name() { return N.browser('name'); },
  get version() { return N.browser('version'); },
  get currentSpeed() { return N.browser('speed'); },
  get currentFrameRate() { return N.browser('framerate'); },
  get description() { return N.browser('description'); },
  set description(value) { N.setDescription(String(value)); },
  get currentScene() { return context(self); },
  get supportedComponents() { return array('ComponentInfoArray', N.browser('components').map((x) => component(...x))); },
  get supportedProfiles() { return array('ProfileInfoArray', N.browser('profiles').map(profile)); },
  getName() { return browser.name; },
  getVersion() { return browser.version; },
  getCurrentSpeed() { return browser.currentSpeed; },
  getCurrentFrameRate() { return browser.currentFrameRate; },
  setDescription(value) { browser.description = value; },
  getProfile(name) {
    return need(browser.supportedProfiles.find((x) => x.name === String(name)), 'The profile "' + name + '" is not supported.');
  },
  getComponent(name, level) {
    const found = browser.supportedComponents.find((x) => x.name === String(name));
    if (!found || (level !== undefined && level > found.level)) throw new Error('The component "' + name + '" is not supported.');
    return component(found.name, level === undefined ? found.level : level);
  },
  createScene(profileinfo, ...components) {
    const name = profileinfo && typeof profileinfo === 'object' ? profileinfo.name : profileinfo;
    return context(N.createScene(name ? String(name) : 'Core', components.map((x) => [x.name, x.level])));
  },
  createX3DFromString(text) { return context(need(N.fromString(String(text)), 'The text is not an X3D scene.')); },
  createX3DFromURL(url, callback, object) {
    const urls = strings(url);
    if (callback === undefined || callback === null) return context(need(N.fromURL(urls), 'The file could not be read.'));
    const call = typeof callback === 'function' ? callback :
      object && typeof object[callback] === 'function' ? object[callback] : find(String(callback));
    if (!call) throw new TypeError('A function is expected.');
    N.later(() => call.call(object, context(N.fromURL(urls))));
    return null;
  },
  loadURL(url, parameter) { if (!N.loadURL(strings(url), strings(parameter))) throw new Error('The file could not be read.'); },
  replaceWorld(scene) {
    if (scene !== null && !(scene instanceof X3DScene) && !(scene && scene[S] && scene[S].type === 'MFNode')) {
      throw new TypeError('An X3DScene is expected.');
    }
    if (scene && !(scene instanceof X3DScene)) {
      const nodelist = scene;
      scene = browser.createScene('Immersive');
      scene.rootNodes = nodelist;
    }
    N.replaceWorld(scene === null ? null : scene[S]);
  },
  importDocument() { throw new Error('There is no document object model.'); },
  getRenderingProperty(name) { const value = N.rendering(String(name)); return value === null ? '' : String(value); },
  addBrowserListener(name, object) {
    const key = typeof name === 'function' ? name : String(name);
    if (listeners.size === 0) N.listen(true);
    listeners.set(key, object);
  },
  removeBrowserListener(name) {
    listeners.delete(typeof name === 'function' ? name : String(name));
    if (listeners.size === 0) N.listen(false);
  },
  firstViewpoint() { N.viewpoint('first'); },
  lastViewpoint() { N.viewpoint('last'); },
  nextViewpoint() { N.viewpoint('next'); },
  previousViewpoint() { N.viewpoint('previous'); },
  changeViewpoint(name) { return N.changeViewpoint(String(name)); },
  print, println,
  toString() { return '[object X3DBrowser]'; }
};
const fixed = (name, value) => Object.defineProperty(global, name, { value, writable: false, enumerable: true, configurable: true });
fixed('Browser', browser);
fixed('X3DConstants', constants);
N.typeNames().forEach(constant);
'X3DProtoInstance X3DBoundedObject X3DMetadataObject X3DUrlObject'.split(' ').forEach((name) => {
  if (!(name in constants)) constant(name);
});
Object.freeze(constants);
Object.assign(global, { print, println, TRUE: true, FALSE: false });

// *** For the engine.
own = null;
own = node(N.script(), self);
return {
  script: own,
  start() {
    for (const [name, , accesstype] of N.userFields()) {
      if (accesstype === 1) continue;
      const ref = nodefield(own[S], name);
      const names = accesstype === 2 ? [name, name + '_changed'] : accesstype === 3 ? [name, name + '_changed', 'set_' + name] : [name];
      for (const other of names) {
        if (other in global && other !== name) continue;
        Object.defineProperty(global, other, { get: () => read(ref), set: (value) => assign(ref, value), configurable: true, enumerable: true });
      }
    }
    for (const name of ['directOutput', 'mustEvaluate', 'url']) {
      if (!(name in global)) {
        const ref = nodefield(own[S], name);
        Object.defineProperty(global, name, { get: () => read(ref), set: (value) => assign(ref, value), configurable: true, enumerable: true });
      }
    }
  },
  // The function for a field can have the name of its event.
  handler(name, accesstype) {
    return (accesstype === 3 && find('set_' + name)) || find(name) || (/[^\w$]/.test(name) && typeof global[name] === 'function' ? global[name] : null);
  },
  find,
  event(call, type, raw, time) { call.call(own, wrap(type, raw), time); },
  browserEvent(event) {
    for (const [name, object] of [...listeners]) {
)JS",
R"JS(      const call = typeof name === 'function' ? name : object && typeof object[name] === 'function' ? object[name] : find(name);
      if (call) call.call(object, constants[events[event]]);
    }
  }
};
})
)JS"
};

#endif // !COIN_SOX3DECMASCRIPTLIBRARYP_H
