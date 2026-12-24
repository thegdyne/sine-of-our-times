#!/usr/bin/env python3
"""What the panel costs on this machine, and why. For finding the lag; not part of the plugin.

  python3 tools/panel-probe/probe.py            every measurement, about three minutes, then sends them
  python3 tools/panel-probe/probe.py --no-send  the same, kept here
"""
import glob, http.server, json, mimetypes, os, re, subprocess, sys, threading, time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
SOURCE = REPO + "/source/"
APP = REPO + "/build-linux-release/Pamplejuce_artefacts/Release/Standalone/Sine of Our Times"
TICK = os.sysconf("SC_CLK_TCK")


def descendants(root):
    parents = {}
    for path in glob.glob("/proc/[0-9]*/stat"):
        try:
            text = open(path).read()
        except OSError:
            continue
        parents[int(text.split(" ", 1)[0])] = int(text.rsplit(")", 1)[1].split()[1])
    found = {root}
    while True:
        more = {p for p, up in parents.items() if up in found} - found
        if not more:
            return found
        found |= more


def threads(root):
    """Processor time so far of each thread under root: {(process, thread, id): ticks}"""
    out = {}
    for pid in descendants(root):
        try:
            process = open(f"/proc/{pid}/comm").read().strip()
        except OSError:
            continue
        for path in glob.glob(f"/proc/{pid}/task/[0-9]*/stat"):
            try:
                text = open(path).read()
            except OSError:
                continue
            rest = text.rsplit(")", 1)[1].split()
            out[(process, text[text.index("(") + 1:text.rindex(")")], path)] = int(rest[11]) + int(rest[12])
    return out


def clocks():
    out = []
    for path in glob.glob("/sys/devices/system/cpu/cpu[0-9]*/cpufreq/scaling_cur_freq"):
        try:
            out.append(int(open(path).read()) / 1000)
        except OSError:
            pass
    return out


def watch(root, seconds):
    before, start, speeds = threads(root), time.time(), []
    while time.time() - start < seconds:
        speeds += clocks()
        time.sleep(0.25)
    after, took = threads(root), time.time() - start
    groups = {}
    for key, ticks in after.items():
        name = key[0] + " / " + re.sub(r"[#\d]+$", "", key[1])
        groups[name] = groups.get(name, 0) + (ticks - before.get(key, 0)) * 100 / TICK / took
    total = {}
    for name, share in groups.items():
        process = name.split(" / ")[0]
        total[process] = total.get(process, 0) + share
    lines = ["   " + ", ".join(f"{p} {s:.0f}%" for p, s in sorted(total.items(), key=lambda x: -x[1]) if s >= 0.5)]
    lines.append("   threads: " + ", ".join(f"{n.split(' / ')[1]} {s:.0f}%" for n, s in sorted(groups.items(), key=lambda x: -x[1])[:7] if s >= 1))
    if speeds:
        lines.append(f"   clocks: {sum(speeds) / len(speeds):.0f} MHz on average, fastest {max(speeds):.0f}")
    return lines


def page():
    """The panel on its own in WebKitGTK, as JUCE sets it up, with everything on it moving."""
    import gi
    gi.require_version("Gtk", "3.0")
    gi.require_version("WebKit2", "4.1")
    from gi.repository import GLib, Gtk, WebKit2

    ui = SOURCE + "capsules/sine-of-our-times/ui/"

    class Files(http.server.BaseHTTPRequestHandler):
        def log_message(self, *a):
            pass

        def do_GET(self):
            path = self.path.split("?")[0].lstrip("/") or "index.html"
            if path == "plugin/plugin.js":
                path = HERE + "/fakehost.js"
            elif path.startswith("plugin/"):
                path = SOURCE + "ui/" + path[7:]
            elif path.startswith("library/"):
                path = SOURCE + path
            else:
                path = ui + path
            if ".." in self.path or not os.path.isfile(path):
                self.send_response(404)
                self.end_headers()
                return
            data = open(path, "rb").read()
            self.send_response(200)
            self.send_header("Content-Type", mimetypes.guess_type(path)[0] or "text/plain")
            self.send_header("Content-Length", str(len(data)))
            self.end_headers()
            self.wfile.write(data)

    server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Files)
    threading.Thread(target=server.serve_forever, daemon=True).start()
    window = Gtk.Window(title="Panel probe")
    window.set_default_size(1120, 703)
    view = WebKit2.WebView()
    view.get_settings().set_hardware_acceleration_policy(WebKit2.HardwareAccelerationPolicy.NEVER)
    window.add(view)
    window.show_all()
    css, before = os.environ.get("CSS", ""), os.environ.get("JS", "")

    def run(code, done=None):
        view.run_javascript(code, None, done)

    def start():
        run("{const e=document.createElement('style');e.textContent=" + json.dumps(css) + ";document.head.append(e)}" + before
            + (";HOST.live()" if not os.environ.get("STILL") else "") + ";window.F=0;(function f(){F++;requestAnimationFrame(f)})();window.T=performance.now()")
        return False

    def tell():
        def told(source, result):
            print(view.run_javascript_finish(result).get_js_value().to_string(), flush=True)
        run("`${innerWidth}x${innerHeight}, ${devicePixelRatio} dots a pixel, ${Math.round(F*1000/(performance.now()-T))} frames a second, light ${document.documentElement.classList.contains('lab-light')}`", told)
        return False

    print(f"WebKitGTK {WebKit2.get_major_version()}.{WebKit2.get_minor_version()}.{WebKit2.get_micro_version()}", flush=True)
    view.connect("load-changed", lambda _, e: e == WebKit2.LoadEvent.FINISHED and GLib.timeout_add(2500, start))
    view.load_uri(f"http://127.0.0.1:{server.server_port}/")
    GLib.timeout_add(10500, tell)
    Gtk.main()


out = []


def say(line):
    print(line, flush=True)
    out.append(line)


def measure(name, command, wait, seconds, **more):
    say(f"== {name}")
    env = {**os.environ, "GDK_BACKEND": "x11", **more}
    child = subprocess.Popen(command, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, start_new_session=True)
    said = []
    threading.Thread(target=lambda: [said.append(x.rstrip()) for x in child.stdout], daemon=True).start()
    time.sleep(wait)
    if child.poll() is not None:
        say("   it closed by itself: " + " | ".join(said[-4:]))
        return
    for line in watch(child.pid, seconds):
        say(line)
    for _ in range(20 if "--page" in command else 0):
        if any("a second" in x for x in said):
            break
        time.sleep(0.25)
    for line in [x for x in said if "a second" in x or x.startswith("WebKitGTK")]:
        say("   " + line)
    os.killpg(child.pid, 15)
    try:
        child.wait(5)
    except subprocess.TimeoutExpired:
        os.killpg(child.pid, 9)
    time.sleep(1)


def main():
    if subprocess.run([sys.executable, "-c", "import gi; gi.require_version('WebKit2', '4.1'); from gi.repository import WebKit2"], capture_output=True).returncode:
        sys.exit("error: needs python3-gobject and webkit2gtk4.1: sudo dnf install python3-gobject webkit2gtk4.1")
    commit = subprocess.run(["git", "-C", REPO, "log", "-1", "--format=%h %s"], capture_output=True, text=True).stdout.strip()
    say(f"{commit}")
    cpu = re.search(r"model name\s*: (.*)", open("/proc/cpuinfo").read())
    say(f"{cpu[1] if cpu else '?'}, {os.cpu_count()} threads")
    for path in ("scaling_governor", "energy_performance_preference", "cpuinfo_max_freq"):
        try:
            say(f"{path}: " + open(f"/sys/devices/system/cpu/cpu0/cpufreq/{path}").read().strip())
        except OSError:
            pass
    say("screen: " + ", ".join(f"{k}={os.environ[k]}" for k in ("XDG_SESSION_TYPE", "XDG_CURRENT_DESKTOP", "GDK_SCALE", "GDK_DPI_SCALE") if k in os.environ))
    if os.path.exists(APP):
        measure("the real app", [APP], 8, 6)
        measure("the real app, painting on one thread", [APP], 8, 6, WEBKIT_SKIA_CPU_PAINTING_THREADS="0")
    else:
        say("no release build: the real app is left out")
    me = [sys.executable, os.path.abspath(__file__), "--page"]
    flat = "*,*::before,*::after{filter:none!important;box-shadow:none!important}"
    for name, more in [
        ("the panel alone", {}),
        ("the panel alone, painting on one thread", {"WEBKIT_SKIA_CPU_PAINTING_THREADS": "0"}),
        ("nothing moving", {"STILL": "1"}),
        ("no shadows or filters", {"CSS": flat}),
        ("no wood", {"CSS": ".panel{background:#6a4024!important}"}),
        ("no screen", {"CSS": "#screen{display:none!important}"}),
        ("only the screen", {"CSS": ".v-moves,.v-lively,.meter{display:none!important}"}),
        ("everything flat", {"CSS": flat + ".panel,.pane{background:#6a4024!important}canvas.still,.panel::before{display:none!important}"}),
    ]:
        measure(name, me, 5, 5, **more)
    text = "\n".join(out).replace(os.path.expanduser("~"), "~") + "\n"
    if "--no-send" in sys.argv:
        return

    def git(*a, **k):
        return subprocess.run(["git", "-C", REPO, *a], capture_output=True, text=True, check=True, **k).stdout.strip()
    blob = git("hash-object", "-w", "--stdin", input=text)
    tree = git("mktree", input=f"100644 blob {blob}\tprobe.txt\n")
    commit = git("commit-tree", tree, "-m", "Panel probe [skip ci]")
    git("push", "-f", "origin", f"{commit}:refs/heads/panel-probe-results")
    print("==> Sent to Claude.")


page() if "--page" in sys.argv else main()
