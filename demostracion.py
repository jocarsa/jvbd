from jvbdpy import JVBDClient

db = JVBDClient(bin_path="jvbd")  # o "jvbd" si lo instalaste en /usr/local/bin

db.crear_bd("empresa2")
db.crear_coleccion("empresa2", "facturas")
db.insertar("empresa2", "facturas", "factura1", "# factura1\n\nContenido")
print(db.leer("empresa2", "facturas", "factura1"))

print(db.listar_bds())
print(db.listar_colecciones("empresa2"))
print(db.listar_documentos("empresa2", "facturas"))

