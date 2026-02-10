class JVBDError(Exception):
    """Error base del conector JVBD."""


class JVBDCommandError(JVBDError):
    """Fallo al ejecutar el binario jvbd."""

    def __init__(self, cmd: list[str], returncode: int, stderr: str, stdout: str = ""):
        self.cmd = cmd
        self.returncode = returncode
        self.stderr = stderr
        self.stdout = stdout
        super().__init__(f"JVBDCommandError({returncode}): {stderr.strip()}")

