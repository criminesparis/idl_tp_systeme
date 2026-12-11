"""Compare un mini-shell à sh sur les fichiers de tests.

Usage: python3 tests/run.py ./msh [ETAPE]

Chaque fichier tests/etapeN_*.msh contient des commandes. Il est passé sur
l'entrée standard du mini-shell et sur celle de sh, chacun dans sa copie du
répertoire tests/data. Les sorties standard et les codes de retour doivent
être identiques. Quand un fichier .attendu accompagne le test, la sortie du
mini-shell est comparée à ce fichier et non à celle de sh.
"""
import glob
import os
import shutil
import subprocess
import sys

TIMEOUT = 10  # secondes: un tube mal fermé bloque le shell pour toujours

here = os.path.dirname(os.path.abspath(__file__))
shell = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.join(here, "..", "msh")
last = int(sys.argv[2]) if len(sys.argv) > 2 else 6
tmp = os.path.join(here, "tmp")
if not os.access(shell, os.X_OK):
    sys.exit(f"{shell} n'existe pas ou n'est pas exécutable. Lancez make d'abord.")


def run(command, script, name):
    """Lance command avec script sur son entrée, dans une copie neuve de data."""
    workdir = os.path.join(tmp, name)
    shutil.rmtree(workdir, ignore_errors=True)
    shutil.copytree(os.path.join(here, "data"), workdir)
    with open(script, "rb") as stdin:
        try:
            r = subprocess.run(command, stdin=stdin, stdout=subprocess.PIPE,
                               stderr=subprocess.PIPE, cwd=workdir, timeout=TIMEOUT)
            return r.stdout.decode(errors="replace"), r.returncode, r.stderr.decode(errors="replace")
        except subprocess.TimeoutExpired:
            return None, None, ""


failed = False
for step in range(1, last + 1):
    scripts = sorted(glob.glob(os.path.join(here, f"etape{step}_*.msh")))
    passed = 0
    for script in scripts:
        name = os.path.basename(script)[:-4]
        out, code, err = run([shell], script, "msh")
        expected_file = script[:-4] + ".attendu"
        if os.path.exists(expected_file):
            ref_out, ref_code = open(expected_file).read(), 0
        else:
            ref_out, ref_code, _ = run(["sh"], script, "sh")
        if out == ref_out and code == ref_code:
            passed += 1
            continue
        failed = True
        print(f"  ÉCHEC {name}")
        if out is None:
            print(f"    le shell ne rend pas la main après {TIMEOUT} s (tube non fermé ?)")
            continue
        if out != ref_out:
            print("    sortie attendue :")
            for line in ref_out.splitlines()[:12]:
                print(f"      {line}")
            print("    sortie obtenue :")
            for line in out.splitlines()[:12]:
                print(f"      {line}")
        if code != ref_code:
            print(f"    code de retour attendu {ref_code}, obtenu {code}")
        if err.strip():
            print("    sortie d'erreur :")
            for line in err.splitlines()[:6]:
                print(f"      {line}")
    print(f"étape {step} : {passed}/{len(scripts)}")
shutil.rmtree(tmp, ignore_errors=True)
sys.exit(1 if failed else 0)
