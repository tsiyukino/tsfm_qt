import os
import xml.etree.ElementTree as ET

QRC_FILE = "resources.qrc"
ICONS_DIR = "icons"
PREFIX = "/"

# --- Load existing QRC ---
tree = ET.parse(QRC_FILE)
root = tree.getroot()

if root.tag != "RCC":
    raise RuntimeError("Not a valid .qrc file (missing <RCC>)")

qresource = None
for qr in root.findall("qresource"):
    if qr.attrib.get("prefix") == PREFIX:
        qresource = qr
        break

if qresource is None:
    raise RuntimeError(f"No <qresource prefix=\"{PREFIX}\"> found")

# --- Collect existing files ---
existing_files = {f.text for f in qresource.findall("file")}

# --- Add new SVGs ---
added = False
for name in sorted(os.listdir(ICONS_DIR)):
    if name.lower().endswith(".svg"):
        path = f"{ICONS_DIR}/{name}"
        if path not in existing_files:
            file_elem = ET.Element("file")
            file_elem.text = path
            qresource.append(file_elem)
            added = True
            print(f"Added: {path}")

# --- Pretty-print (Qt-style indentation) ---
def indent(elem, level=0):
    i = "\n" + level * "    "
    if len(elem):
        if not elem.text or not elem.text.strip():
            elem.text = i + "    "
        for child in elem:
            indent(child, level + 1)
        if not child.tail or not child.tail.strip():
            child.tail = i
    if level and (not elem.tail or not elem.tail.strip()):
        elem.tail = i

indent(root)

# --- Write back ---
tree.write(QRC_FILE, encoding="utf-8", xml_declaration=False)

if not added:
    print("No new SVG files found.")
