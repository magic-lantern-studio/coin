// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this source file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashSet;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Set;
import java.util.TreeMap;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * Writes the interfaces of the concrete nodes, such as org.web3d.x3d.sai.shape.Material,
 * with the rules in ISO/IEC 19777-2, Annex C. This is run when Coin is compiled, so
 * that they are always for the nodes Coin has.
 *
 * Usage: java GenerateNodes.java X3DTypeInfoData.icc sai-source-directory output-directory
 */
public class GenerateNodes {
    private static final String PACKAGE = "org.web3d.x3d.sai";

    private static final Pattern CONFORMS = Pattern.compile("conforms_(\\w+)\\[\\] = \\{(.*?)NULL\\s*\\};", Pattern.DOTALL);
    private static final Pattern FIELDS = Pattern.compile("FieldInfo fields_(\\w+)\\[\\] = \\{(.*?)\\n\\};", Pattern.DOTALL);
    private static final Pattern FIELD = Pattern.compile(
        "\\{ \"(\\w+)\", \"(\\w+)\", SoX3DTypeInfo::(\\w+), \\d+, (?:NULL|(?:\\s*\"(?:[^\"\\\\]|\\\\.)*\")+),\\s*(?:NULL|\"([^\"]*)\"),");
    private static final Pattern NODE = Pattern.compile("\\{ \"(\\w+)\", \"([\\w-]+)\", \\d+, (?:NULL|\"\\w*\"),\\s*conforms_(\\w+), (\\d+),");
    private static final Pattern EXTENDS = Pattern.compile("public interface (\\w+) extends ([\\w, ]+?) \\{");

    private final Map<String, String> components = new TreeMap<>();
    private final Map<String, List<String>> parents = new TreeMap<>();

    public static void main(String[] arguments) throws IOException {
        new GenerateNodes().run(Paths.get(arguments[0]), Paths.get(arguments[1]), Paths.get(arguments[2]));
    }

    private static String read(Path file) throws IOException {
        return new String(Files.readAllBytes(file), StandardCharsets.UTF_8);
    }

    private void run(Path table, Path sai, Path output) throws IOException {
        String text = read(table);
        Map<String, Integer> numbers = new TreeMap<>();
        Matcher node = NODE.matcher(text);
        while (node.find()) {
            components.put(node.group(1), node.group(2).toLowerCase(Locale.ROOT).replace("-", ""));
            numbers.put(node.group(1), Integer.valueOf(node.group(4)));
        }
        Map<String, List<String>> types = new TreeMap<>();
        Matcher conforms = CONFORMS.matcher(text);
        while (conforms.find()) {
            List<String> list = new ArrayList<>();
            Matcher name = Pattern.compile("\"(\\w+)\"").matcher(conforms.group(2));
            while (name.find()) list.add(name.group(1));
            types.put(conforms.group(1), list);
        }
        Map<String, List<String[]>> fields = new TreeMap<>();
        Matcher list = FIELDS.matcher(text);
        while (list.find()) {
            List<String[]> found = new ArrayList<>();
            Matcher field = FIELD.matcher(list.group(2));
            while (field.find()) found.add(new String[] { field.group(1), field.group(2), field.group(3), field.group(4) });
            fields.put(list.group(1), found);
        }
        if (components.isEmpty() || !components.keySet().equals(types.keySet())) {
            throw new IOException("The table of nodes in " + table + " could not be read.");
        }
        for (String name : components.keySet()) {
            List<String[]> found = fields.getOrDefault(name, new ArrayList<>());
            if (!types.containsKey(name) || found.size() != numbers.get(name)) {
                throw new IOException("The table of " + name + " in " + table + " could not be read.");
            }
            write(sai, output, name, types.get(name), found);
        }
    }

    private List<String> getParents(Path sai, String type) throws IOException {
        List<String> result = parents.get(type);
        if (result != null) return result;
        result = new ArrayList<>();
        Matcher matcher = EXTENDS.matcher(read(sai.resolve(type + ".java")));
        if (matcher.find()) {
            for (String parent : matcher.group(2).split(", ")) {
                result.add(parent);
                result.addAll(getParents(sai, parent));
            }
        }
        parents.put(type, result);
        return result;
    }

    private void write(Path sai, Path output, String name, List<String> types, List<String[]> fields) throws IOException {
        // ISO/IEC 19777-2 has two types which X3D does not use any more.
        Set<String> all = new LinkedHashSet<>(types);
        if (name.equals("Text")) all.add("X3DTextNode");
        if (name.equals("AudioClip")) all.add("X3DAudioClipNode");
        if (name.equals("TextureTransform")) all.add("X3DTextureTransform2DNode");
        Set<String> covered = new HashSet<>();
        for (String type : all) covered.addAll(getParents(sai, type));
        all.removeAll(covered);

        String component = components.get(name);
        StringBuilder text = new StringBuilder();
        text.append("// Generated from the table of nodes in Coin. Do not edit.\n\npackage ").append(PACKAGE).append('.').append(component);
        text.append(";\n\nimport ").append(PACKAGE).append(".*;\n\n/** The node ").append(name).append(". */\n");
        text.append("public interface ").append(name).append(" extends ").append(String.join(", ", all)).append(" {\n");
        // Fields such as coordIndex and set_coordIndex have the same methods.
        Set<String> methods = new LinkedHashSet<>();
        for (String[] field : fields) {
            if (!field[0].equals("metadata")) addMethods(methods, field[0], field[1], field[2], field[3]);
        }
        for (String method : methods) text.append("    ").append(method).append(";\n");
        text.append("}\n");
        Path directory = output.resolve(PACKAGE.replace('.', '/')).resolve(component);
        Files.createDirectories(directory);
        Files.write(directory.resolve(name + ".java"), text.toString().getBytes(StandardCharsets.UTF_8));
    }

    private void addMethods(Set<String> methods, String field, String type, String access, String nodetypes) {
        String name = field.startsWith("set_") ? field.substring(4) : field.replaceFirst("_changed$", "Changed");
        name = Character.toUpperCase(name.charAt(0)) + name.substring(1);
        String element = getElement(type.substring(2));
        boolean multi = type.startsWith("MF") || type.equals("SFImage");
        boolean single = !multi && Arrays.asList("Bool", "Int32", "Float", "Double", "Time", "String", "Node").contains(type.substring(2));
        if (!access.equals("INPUT_ONLY")) {
            if (multi) methods.add("int getNum" + name + "()");
            methods.add(single ? element + " get" + name + "()" : "void get" + name + "(" + element + "[] value)");
        }
        if (access.equals("OUTPUT_ONLY")) return;
        if (type.equals("SFNode") && nodetypes != null && !nodetypes.contains("|") && !nodetypes.equals("X3DNode")) {
            element = components.containsKey(nodetypes) ? PACKAGE + "." + components.get(nodetypes) + "." + nodetypes : nodetypes;
            methods.add("void set" + name + "(X3DProtoInstance value) throws InvalidFieldValueException");
        }
        methods.add("void set" + name + "(" + element + (single ? "" : "[]") + " value)");
    }

    private static String getElement(String type) {
        switch (type) {
        case "Bool": return "boolean";
        case "Int32": case "Image": return "int";
        case "Time": return "double";
        case "String": return "String";
        case "Node": return "X3DNode";
        default: return type.endsWith("d") || type.equals("Double") ? "double" : "float";
        }
    }
}
