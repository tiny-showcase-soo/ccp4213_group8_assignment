import { Terminal } from "https://cdn.jsdelivr.net/npm/@xterm/xterm@6.0.0/lib/xterm.mjs";
import { FitAddon } from "https://cdn.jsdelivr.net/npm/@xterm/addon-fit@0.11.0/lib/addon-fit.mjs";
import { openpty } from "./vendor/xterm-pty.mjs";
import initEmscripten from "./Group8.mjs";

const terminalEl = document.getElementById("terminal");
const restartBtn = document.getElementById("restart");

const term = new Terminal({
  cursorBlink: true,
  fontSize: 14,
  lineHeight: 1.2,
  fontFamily: "Menlo, Monaco, 'Cascadia Mono', 'Courier New', monospace",
  scrollback: 5000,
  theme: {
    background: "#0d1117",
    foreground: "#e6edf3",
    cursor: "#58a6ff",
    selectionBackground: "#264f78",
  },
});
const fit = new FitAddon();
term.loadAddon(fit);
term.open(terminalEl);
fit.fit();
term.focus();
terminalEl.addEventListener("click", () => term.focus());
window.addEventListener("resize", () => fit.fit());

const { master, slave } = openpty();
term.loadAddon(master);

// Expose for automated testing / debugging
window.__term = term;

const onExit = (detail) => {
  if (detail) {
    slave.write(`\r\n\x1b[31m${detail}\x1b[0m\r\n`);
  }
  slave.write("\r\n\x1b[33m=== Program ended. Click Restart to run it again. ===\x1b[0m\r\n");
  restartBtn.hidden = false;
};

term.write("Loading Clinic Appointment Program...\r\n");

try {
  await initEmscripten({ pty: slave });
  onExit();
} catch (err) {
  if (err && (err.name === "ExitStatus" || typeof err.status === "number")) {
    onExit();
  } else {
    onExit(`Failed to start: ${err && err.message ? err.message : err}`);
    console.error(err);
  }
}

restartBtn.addEventListener("click", () => location.reload());
