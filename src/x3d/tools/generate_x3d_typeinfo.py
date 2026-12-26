#!/usr/bin/env python3
# COPYRIGHT_BEGIN
#
# The MIT License (MIT)
#
# Copyright (c) 2026 Wizzer Works
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
#
#  For information concerning this source file, contact Mark S. Millard,
#  of Wizzer Works at msm@wizzerworks.com.
#
#  More information concerning Wizzer Works may be found at
#
#      http://www.wizzerworks.com
#
# COPYRIGHT_END

"""Generate Coin's X3D 3.3 type tables from the X3D Unified Object Model.

Usage:
  generate_x3d_typeinfo.py X3dUnifiedObjectModel-3.3.xml [output directory]

The object model is published by the Web3D Consortium at
https://www.web3d.org/specifications/X3dUnifiedObjectModel-3.3.xml

The output is checked in, so this is only run when the object model or this
script changes. Output directory defaults to src/x3d/generated. It writes:

  X3DTypeInfoData.icc   the table behind SoX3DTypeInfo
  SoX3DNodeFieldsP.h    one field registration macro per X3D node type

Where the object model and ISO/IEC 19775-1 disagree the ISO text wins; put
the correction in OVERRIDES below, with a reference to the clause.
"""

import hashlib
import os
import re
import sys
import xml.etree.ElementTree as ElementTree

# Corrections to the object model, found by comparing it with the node
# definitions in ISO/IEC 19775-1:2013: type -> field -> attributes to replace,
# or None to drop the field. Fields the object model lacks are added.
#
# Differences where the ISO listing is itself inconsistent and the object
# model was kept: Contact.minbounceSpeed (its description has minBounceSpeed),
# UniversalJoint.stopBounce1 (all its siblings are named stop1*), LayoutGroup
# bboxSize 0 0 0 (X3DGroupingNode has -1 -1 -1), and matchCriterion, which
# only the abstract X3DPickSensorNode lists.
INIT = {'accessType': 'initializeOnly'}
IN_OUT = {'accessType': 'inputOutput'}
ONE = {'default': '1'}
FONT_STYLE = {'type': 'SFString', 'accessType': 'initializeOnly', 'default': 'PLAIN'}
OUT_TIME = {'type': 'SFTime', 'accessType': 'outputOnly'}
PDU = {
    'applicationID': ONE, 'rtpHeaderExpected': IN_OUT,
    'readInterval': {'type': 'SFFloat'}, 'writeInterval': {'type': 'SFFloat'}}
JOINTS = {'acceptableNodeTypes': 'HAnimJoint|HAnimSegment|HAnimSite'}
OVERRIDES = {
    'BooleanTrigger': {'solid': None},
    'CollisionCollection': {'bboxCenter': None, 'bboxSize': None},
    'Cone': {'bottom': INIT},
    'ConeEmitter': {'mass': INIT},
    'Cylinder': {'bottom': INIT, 'top': INIT},
    'CylinderSensor': {'axisRotation': {'default': '0 1 0 0'}},
    'DISEntityManager': {'applicationID': ONE},
    'DoubleAxisHingeJoint': {
        'stop1Bounce': {'name': 'stopBounce1'},
        'stop1ConstantForceMix': {'name': 'stopConstantForceMix1'},
        'stop1ErrorCorrection': {'name': 'stopErrorCorrection1'}},
    'EspduTransform': {
        'applicationID': ONE, 'eventApplicationID': ONE,
        'munitionApplicationID': ONE,
        'entitySubcategory': {'name': 'entitySubCategory'}},
    'ExplosionEmitter': {'mass': INIT},
    'Extrusion': {
        'beginCap': INIT, 'ccw': INIT, 'convex': INIT,
        'creaseAngle': {'type': 'SFFloat', 'accessType': 'initializeOnly'},
        'crossSection': INIT, 'endCap': INIT, 'orientation': INIT,
        'scale': INIT, 'spine': INIT},
    'FloatVertexAttribute': {'name': INIT},
    'FontStyle': {'style': FONT_STYLE},
    'GeoProximitySensor': {'size': IN_OUT},
    'HAnimHumanoid': {'skin': {'acceptableNodeTypes': 'X3DChildNode'}},
    'HAnimJoint': {
        'addChildren': JOINTS, 'children': JOINTS, 'removeChildren': JOINTS,
        'llimit': {'default': ''}, 'ulimit': {'default': ''}},
    'Layout': {'size': IN_OUT},
    'Matrix3VertexAttribute': {'name': INIT},
    'Matrix4VertexAttribute': {'name': INIT},
    'PointEmitter': {'mass': INIT},
    'PolylineEmitter': {'mass': INIT},
    'ProximitySensor': {'size': IN_OUT},
    'ReceiverPdu': dict(PDU, transmitterApplicationID=ONE),
    'RigidBody': {
        'disableTime': {'type': 'SFFloat'},
        'finiteRotationAxis': {'default': '0 0 0'}},
    'RigidBodyCollection': {'disableTime': {'type': 'SFFloat'}},
    'ScreenFontStyle': {'style': FONT_STYLE},
    'SignalPdu': PDU,
    'SplinePositionInterpolator': {'closed': IN_OUT},
    'SplinePositionInterpolator2D': {'closed': IN_OUT},
    'SplineScalarInterpolator': {'closed': IN_OUT},
    'SurfaceEmitter': {
        'mass': INIT,
        'coordIndex': {'type': 'MFInt32', 'accessType': 'initializeOnly',
                       'default': '-1', 'minInclusive': '-1'},
        'set_coordIndex': {'type': 'MFInt32', 'accessType': 'inputOnly'}},
    'TransformSensor': {'size': IN_OUT},
    'TransmitterPdu': PDU,
    'ViewpointGroup': {'size': IN_OUT},
    'VisibilitySensor': {'size': IN_OUT},
    'VolumeEmitter': {'mass': INIT},
    'WindPhysicsModel': {'direction': {'default': '0 0 0'}},
    'WorldInfo': {'info': INIT, 'title': INIT},
    'X3DEnvironmentalSensorNode': {
        'enterTime': OUT_TIME, 'exitTime': OUT_TIME, 'size': IN_OUT},
    'X3DLightNode': {
        'global': {'type': 'SFBool', 'accessType': 'inputOutput', 'default': 'false'}},
    'X3DParticleEmitterNode': {'mass': INIT},
    'X3DPickableObject': {
        'objectType': {'type': 'MFString', 'accessType': 'inputOutput', 'default': '"ALL"'}},
    'X3DVertexAttributeNode': {'name': INIT}}

# Entries in the object model which are statements or XML elements, not nodes.
STATEMENTS = {
    'ROUTE', 'Scene', 'X3D', 'component', 'field', 'head', 'meta', 'unit',
    'ExternProtoDeclare', 'IS', 'ProtoBody', 'ProtoDeclare', 'ProtoInstance',
    'ProtoInterface', 'connect', 'fieldValue', 'EXPORT', 'IMPORT'}

# Abstract entries which describe X3D field types, not nodes.
NOT_NODES = {'X3DField'}

# Attributes and child statements of the XML encoding, not X3D fields.
NOT_FIELDS = {'DEF', 'USE', 'IS', 'class', 'id', 'style', 'field'}

ACCESS = {
    'initializeOnly': 'INITIALIZE_ONLY', 'inputOnly': 'INPUT_ONLY',
    'outputOnly': 'OUTPUT_ONLY', 'inputOutput': 'INPUT_OUTPUT'}

# X3D type -> (number of components, C++ element type, C++ value type)
NUMERIC = {
    'Float': (1, 'float', 'float'), 'Double': (1, 'double', 'double'),
    'Int32': (1, 'int32_t', 'int32_t'), 'Time': (1, 'double', 'SbTime'),
    'Vec2f': (2, 'float', 'SbVec2f'), 'Vec3f': (3, 'float', 'SbVec3f'),
    'Vec4f': (4, 'float', 'SbVec4f'), 'Vec2d': (2, 'double', 'SbVec2d'),
    'Vec3d': (3, 'double', 'SbVec3d'), 'Vec4d': (4, 'double', 'SbVec4d'),
    'Color': (3, 'float', 'SbColor'), 'ColorRGBA': (4, 'float', 'SbColor4f'),
    'Rotation': (4, 'float', 'SbRotation'),
    'Matrix3f': (9, 'float', 'SbMatrix3f'),
    'Matrix3d': (9, 'double', 'SbMatrix3d'),
    'Matrix4f': (16, 'float', 'SbMatrix'),
    'Matrix4d': (16, 'double', 'SbDPMatrix')}


def fail(message):
    sys.exit('error: ' + message)


def quote(text):
    if text is None:
        return 'NULL'
    text = text.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n')
    return '"%s"' % text


def literal(element, text):
    if element == 'int32_t':
        return str(int(text))
    value = repr(float(text))
    return value + 'f' if element == 'float' else value


def default_text(ftype, text):
    """Normalized default value in X3D notation."""
    if text is not None:
        return text.strip() if ftype != 'SFString' else text
    if ftype.startswith('MF'):
        return ''
    kind = ftype[2:]
    if kind == 'Bool':
        return 'false'
    if kind == 'Node':
        return 'NULL'
    if kind == 'String':
        return ''
    if kind == 'Image':
        return '0 0 0'
    if kind == 'Rotation':
        return '0 0 1 0'
    count = NUMERIC[kind][0]
    if kind.startswith('Matrix'):
        n = 3 if count == 9 else 4
        return ' '.join('1' if i % (n + 1) == 0 else '0' for i in range(count))
    return ' '.join(['0'] * count)


def values_of(kind, text):
    """List of C++ expressions for the values in 'text'."""
    if kind == 'String':
        return ['SbString(%s)' % quote(re.sub(r'\\(.)', r'\1', s))
                for s in re.findall(r'"((?:[^"\\]|\\.)*)"', text)]
    if kind == 'Bool':
        return [t.upper() for t in text.replace(',', ' ').split()]
    count, element, ctype = NUMERIC[kind]
    parts = [literal(element, t) for t in text.replace(',', ' ').split()]
    if len(parts) % count:
        fail('bad default "%s" for %s' % (text, kind))
    result = []
    for i in range(0, len(parts), count):
        v = parts[i:i + count]
        if kind == 'Rotation':
            result.append('SbRotation(SbVec3f(%s), %s)' % (', '.join(v[:3]), v[3]))
        elif count == 1:
            result.append(v[0])
        else:
            result.append('%s(%s)' % (ctype, ', '.join(v)))
    return result


class Field(object):
    def __init__(self, element, override):
        attributes = dict(element.attrib)
        attributes.update(override)
        self.name = attributes['name']
        self.type = attributes['type']
        self.access = attributes['accessType']
        self.nodes = attributes.get('acceptableNodeTypes')
        # Support level of the field itself, when above that of the node.
        component = element.find('componentInfo')
        self.level = int(component.get('level')) if component is not None else 0
        self.default = None
        if self.access in ('initializeOnly', 'inputOutput'):
            self.default = default_text(self.type, attributes.get('default'))
        self.lower = attributes.get('minInclusive')
        self.lower_open = attributes.get('minExclusive')
        self.upper = attributes.get('maxInclusive')
        self.upper_open = attributes.get('maxExclusive')

    def key(self):
        return (self.type, self.access, self.default)

    def registration(self):
        name, kind = self.name, self.type[2:]
        if self.access == 'inputOnly':
            return ['SO_X3DNODE_ADD_EVENT_IN(%s);' % name]
        if self.access == 'outputOnly':
            return ['SO_X3DNODE_ADD_EVENT_OUT(%s);' % name]
        exposed = 'EXPOSED_' if self.access == 'inputOutput' else ''
        if self.type.startswith('SF'):
            if kind == 'Node':
                value = 'NULL'
            elif kind == 'String':
                value = quote(self.default)
            elif kind == 'Image':
                if self.default != '0 0 0':
                    fail('%s: non-empty SFImage default' % name)
                value = 'SbVec2s(0, 0), 0, NULL'
            else:
                value, = values_of(kind, self.default)
            return ['SO_X3DNODE_ADD_%sFIELD(%s, (%s));' % (exposed, name, value)]
        lines = ['SO_X3DNODE_ADD_EMPTY_%sMFIELD(%s);' % (exposed, name)]
        if self.default and self.default != 'NULL':
            ctype = {'String': 'SbString', 'Bool': 'SbBool'}.get(kind)
            ctype = ctype or NUMERIC[kind][2]
            values = values_of(kind, self.default)
            lines.append('{ const %s defaults[] = { %s };' % (ctype, ', '.join(values)))
            lines.append('  SO_X3DNODE_SET_MFIELD_DEFAULT(%s, %d, defaults); }'
                         % (name, len(values)))
        return lines


class Type(object):
    def __init__(self, element, concrete):
        self.name = element.get('name')
        self.concrete = concrete
        interface = element.find('InterfaceDefinition')
        component = interface.find('componentInfo')
        if component is None:
            fail('no component for ' + self.name)
        self.component = component.get('name')
        self.level = int(component.get('level'))
        base = interface.find('Inheritance')
        self.base = base.get('baseType') if base is not None else None
        self.extra = [e.get('baseType') for e in interface.findall('AdditionalInheritance')]
        container = interface.find('containerField')
        self.container = container.get('default') if container is not None else None
        elements = {f.get('name'): f for f in interface.findall('field')
                    if f.get('name') not in NOT_FIELDS}
        overrides = OVERRIDES.get(self.name, {})
        for name, override in overrides.items():
            if name not in elements:
                if not override or 'accessType' not in override or 'type' not in override:
                    fail('override for unknown field %s.%s' % (self.name, name))
                elements[name] = ElementTree.Element('field', name=name)
        self.fields = [Field(f, overrides.get(name, {}))
                       for name, f in elements.items()
                       if overrides.get(name, {}) is not None]
        self.fields.sort(key=lambda f: f.name)


def read_model(filename):
    root = ElementTree.parse(filename).getroot()
    if root.get('version') != '3.3':
        fail('expected the X3D 3.3 object model')
    types = {}
    for tag, concrete in (('AbstractObjectType', False),
                          ('AbstractNodeType', False), ('ConcreteNode', True)):
        for element in root.iter(tag):
            name = element.get('name')
            if name in STATEMENTS | NOT_NODES or not (concrete or name.startswith('X3D')):
                continue
            if name in types:
                fail('duplicate type ' + name)
            types[name] = Type(element, concrete)
    return types


def ancestors(types, name):
    """All abstract types 'name' conforms to, nearest first."""
    result, queue = [], [name]
    while queue:
        t = types[queue.pop(0)]
        for base in [t.base] + t.extra:
            if base in types and base not in result:
                result.append(base)
                queue.append(base)
    return result


def own_fields(types, t):
    """Fields not already registered, with the same default, by the base."""
    inherited = {}
    if t.base in types:
        inherited = {f.name: f.key() for f in types[t.base].fields}
    return [f for f in t.fields if inherited.get(f.name) != f.key()]


def read_license():
    """The license of this file, for the files which it writes."""
    with open(os.path.abspath(__file__)) as script:
        lines = script.read().split('# COPYRIGHT_END\n')[0].split('# COPYRIGHT_BEGIN\n')[1]
    lines = '# COPYRIGHT_BEGIN\n' + lines + '# COPYRIGHT_END\n'
    return ''.join('//' + line[1:] for line in lines.splitlines(True)) + '\n'


BANNER = '''\
// Generated by src/x3d/tools/generate_x3d_typeinfo.py. Do not edit.
// Source: X3dUnifiedObjectModel-3.3.xml
// SHA-256: %s
'''


def write_table(types, digest, out):
    nodes = sorted(n for n, t in types.items() if t.concrete)
    out.write(read_license())
    out.write(BANNER % digest + '\n')
    for name in nodes:
        t = types[name]
        out.write('static const char * const conforms_%s[] = {\n  %s, NULL\n};\n' % (
            name, ',\n  '.join(quote(a) for a in ancestors(types, name))))
        out.write('static const SoX3DTypeInfo::FieldInfo fields_%s[] = {\n' % name)
        for f in t.fields:
            low, high = f.lower or f.lower_open, f.upper or f.upper_open
            out.write('  { %s, %s, SoX3DTypeInfo::%s, %d, %s,\n    %s, %s, %s, %s, %s },\n' % (
                quote(f.name), quote(f.type), ACCESS[f.access], f.level, quote(f.default),
                quote(f.nodes), quote(low), 'TRUE' if f.lower_open else 'FALSE',
                quote(high), 'TRUE' if f.upper_open else 'FALSE'))
        out.write('};\n\n')
    out.write('// Sorted by name with strcmp(), for binary search.\n')
    out.write('static const SoX3DTypeInfo::NodeInfo x3d_nodes[] = {\n')
    for name in nodes:
        t = types[name]
        out.write('  { %s, %s, %d, %s,\n    conforms_%s, %d, fields_%s },\n' % (
            quote(name), quote(t.component), t.level, quote(t.container),
            name, len(t.fields), name))
    out.write('};\n')
    out.write('static const int x3d_num_nodes = %d;\n' % len(nodes))


def write_macros(types, digest, out):
    out.write(read_license())
    out.write('#ifndef COIN_SOX3DNODEFIELDSP_H\n#define COIN_SOX3DNODEFIELDSP_H\n\n')
    out.write(BANNER % digest)
    out.write('''//
// SO_X3D_ADD_FIELDS_<type>() registers the fields <type> adds to its base
// type, with the access type and default value from the X3D specification.
// Use it in the constructor, after SO_X3DNODE_INTERNAL_CONSTRUCTOR().

''')
    for name in sorted(types):
        lines = []
        for f in own_fields(types, types[name]):
            lines += f.registration()
        body = ['do {'] + ['  ' + l for l in lines] + ['} while (0)']
        out.write('#define SO_X3D_ADD_FIELDS_%s() \\\n  %s\n\n' % (
            name, ' \\\n  '.join(body)))
    out.write('#endif // !COIN_SOX3DNODEFIELDSP_H\n')


def main():
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__)
    here = os.path.dirname(os.path.abspath(__file__))
    directory = sys.argv[2] if len(sys.argv) == 3 else os.path.join(here, '..', 'generated')
    with open(sys.argv[1], 'rb') as model:
        digest = hashlib.sha256(model.read()).hexdigest()
    types = read_model(sys.argv[1])
    if not os.path.isdir(directory):
        os.makedirs(directory)
    for filename, writer in (('X3DTypeInfoData.icc', write_table),
                             ('SoX3DNodeFieldsP.h', write_macros)):
        with open(os.path.join(directory, filename), 'w', newline='\n') as out:
            writer(types, digest, out)
    nodes = [t for t in types.values() if t.concrete]
    print('%d nodes, %d abstract types, %d fields' % (
        len(nodes), len(types) - len(nodes), sum(len(t.fields) for t in nodes)))


if __name__ == '__main__':
    main()
