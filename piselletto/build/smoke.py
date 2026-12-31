"""Verifica che il renderer del bundle compilato esegua JavaScript."""
from pathlib import Path
import subprocess
import sys
import tempfile

binary = Path(sys.argv[1]).resolve(strict=True)
with tempfile.TemporaryDirectory() as directory:
    profile = Path(directory) / "profile"
    page = Path(directory) / "smoke.html"
    page.write_text("<main></main><script>document.querySelector('main').textContent = 6 * 7</script>")
    result = subprocess.run(
        [str(binary), "--headless", f"--user-data-dir={profile}",
         "--dump-dom", page.as_uri()],
        check=True, stdout=subprocess.PIPE, text=True, timeout=90,
    )
    if "<main>42</main>" not in result.stdout:
        sys.exit("Il renderer non ha prodotto il DOM atteso.")
    print("Smoke test superato.")
