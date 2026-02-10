from __future__ import annotations

import subprocess
from dataclasses import dataclass
from pathlib import Path
from typing import Optional, List

from .errors import JVBDCommandError


@dataclass(frozen=True)
class JVBDClient:
    """
    Conector Python para JVBD basado en la CLI.

    - Por defecto busca 'jvbd' en PATH.
    - Si no está instalado, puedes pasar la ruta al binario compilado:
        JVBDClient(bin_path="./jvbd")
    """
    bin_path: str = "jvbd"

    def _run(self, *args: str, input_text: Optional[str] = None) -> str:
        cmd = [self.bin_path, *args]
        p = subprocess.run(
            cmd,
            input=input_text,
            text=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
        )
        if p.returncode != 0:
            raise JVBDCommandError(cmd=cmd, returncode=p.returncode, stderr=p.stderr, stdout=p.stdout)
        return p.stdout

    # --------- comandos del motor (API Python) ---------

    def crear_bd(self, bd: str) -> None:
        self._run("crear_bd", bd)

    def crear_coleccion(self, bd: str, coleccion: str) -> None:
        self._run("crear_coleccion", bd, coleccion)

    def insertar(self, bd: str, coleccion: str, documento: str, markdown: str) -> None:
        self._run("insertar", bd, coleccion, documento, markdown)

    def leer(self, bd: str, coleccion: str, documento: str) -> str:
        return self._run("leer", bd, coleccion, documento)

    def listar_bds(self) -> List[str]:
        out = self._run("listar_bds")
        return [line.strip() for line in out.splitlines() if line.strip()]

    def listar_colecciones(self, bd: str) -> List[str]:
        out = self._run("listar_colecciones", bd)
        return [line.strip() for line in out.splitlines() if line.strip()]

    def listar_documentos(self, bd: str, coleccion: str) -> List[str]:
        out = self._run("listar_documentos", bd, coleccion)
        return [line.strip() for line in out.splitlines() if line.strip()]

    # --------- utilidades ---------

    def existe_bd(self, bd: str) -> bool:
        return bd in self.listar_bds()

    def existe_coleccion(self, bd: str, coleccion: str) -> bool:
        return coleccion in self.listar_colecciones(bd)

    def existe_documento(self, bd: str, coleccion: str, documento: str) -> bool:
        return documento.removesuffix(".md") in self.listar_documentos(bd, coleccion)

