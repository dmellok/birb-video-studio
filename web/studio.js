const $ = (id) => document.getElementById(id),
  el = (tag) => document.createElement(tag);
const { examples, reactions, games } = await (await fetch("/catalog")).json();
const initial = await (await fetch("/sample.json")).json();
const types = {
  chat: "Message",
  reaction: "Reaction",
  draw: "Drawing",
  tune: "Tune",
  game: "Game",
  end: "Closing card",
};
const defaults = {
  chat: ["hi there", "Send a message", "A hello from {left} to {right}."],
  reaction: ["party", "Send a reaction", "A pigeon for every occasion."],
  draw: ["cat", "Draw a reply", "A little sketch goes a long way."],
  tune: ["13586531", "A little tune", "Tap the notes and send them across."],
  game: ["chess", "One last round", "Watch both boards."],
};
let p = structuredClone(examples.facebook),
  selected = 0,
  timing = initial,
  rendered = JSON.stringify(p),
  busy = false;
const video = $("video");
const stamp = (sec) =>
  String(Math.floor(sec / 60)).padStart(2, "0") +
  ":" +
  String(Math.floor(sec % 60)).padStart(2, "0");
function say(s, error = false) {
  $("status").textContent = s;
  $("status").classList.toggle("error", error);
}
function update() {
  const dirty = JSON.stringify(p) !== rendered;
  $("preview").disabled = busy || !dirty;
  $("export").disabled = busy;
  $("resolution").textContent =
    "1080 × " + (p.format === "story" ? 1920 : 1350) + "  ·  25 FPS";
  $("duration").textContent = dirty ? "Draft" : stamp(timing.total / 25);
  if (!busy) say(dirty ? "Preview needs updating" : "Two Sticky simulators");
  return dirty;
}
function edit() {
  $("result").hidden = true;
  $("template").value = "custom";
  update();
  list();
}
function sprite(k, value) {
  const n = reactions.indexOf(value);
  const [sheet, row] = {
    chat: ["ui-16", 0],
    draw: ["ui-16", 12],
    tune: ["object-32", 12],
    game: ["play-32", value === "three" ? 11 : 0],
    reaction: [n >= 12 ? "emoji-2" : "emoji", n % 12],
    end: ["object-32", 21],
  }[k];
  const node = el("i");
  node.style.background =
    "url(/" +
    sheet +
    ".png) 0 -" +
    row * 32 +
    "px / " +
    (k === "reaction" ? 256 : 32) +
    "px auto no-repeat";
  return node;
}
function card(k, item, description, number) {
  const b = el("button"),
    label = el("span"),
    title = el("b"),
    sub = el("small");
  b.className = "scene";
  title.textContent = types[k];
  sub.textContent = description;
  label.append(title, sub);
  b.append(sprite(k, item.value), label);
  if (number) {
    const em = el("em");
    em.textContent = number;
    b.append(em);
  }
  return b;
}
function list() {
  const items = p.outro ? [...p.scenes, p.outro] : p.scenes;
  $("count").textContent = items.length + " shots";
  $("list").replaceChildren(
    ...items.map((row, i) => {
      const k = i === p.scenes.length ? "end" : row.kind;
      const desc =
        k === "end"
          ? row.title
          : p.names[row.side] +
            " · " +
            (games[row.value] && k === "game" ? games[row.value] : row.value);
      const b = card(k, row, desc, String(i + 1).padStart(2, "0"));
      b.setAttribute("aria-current", i === selected);
      b.onclick = () => {
        selected = i;
        list();
        fields();
        if (JSON.stringify(p) === rendered) {
          video.pause();
          const ch = timing.chapters[i];
          video.currentTime = ch
            ? (ch.start + ch.end) * 0.02
            : timing.frames / 25;
        }
      };
      return b;
    }),
  );
  $("add").disabled = p.scenes.length >= 10;
}
function field(root, text, obj, key, options = null, max = 40, hint = "") {
  const label = el("label"),
    input = el(options ? "select" : "input");
  label.textContent = text;
  if (options)
    for (const [value, name] of Object.entries(options))
      input.add(new Option(name, value));
  else input.maxLength = max;
  input.value = obj[key];
  input.oninput = () => {
    obj[key] = key === "side" ? Number(input.value) : input.value;
    edit();
  };
  label.append(input);
  if (hint) {
    const note = el("small");
    note.textContent = hint;
    label.append(note);
  }
  root.append(label);
}
function fields() {
  const isEnd = selected === p.scenes.length,
    row = isEnd ? p.outro : p.scenes[selected],
    k = isEnd ? "end" : row.kind;
  const root = $("fields");
  root.replaceChildren();
  $("sceneNo").textContent = "Shot " + String(selected + 1).padStart(2, "0");
  $("title").textContent = types[k];
  $("up").disabled = isEnd || !selected || k === "game";
  $("down").disabled =
    isEnd || !p.scenes[selected + 1] || p.scenes[selected + 1].kind === "game";
  $("remove").disabled = !isEnd && p.scenes.length === 1;
  const f = (...args) => field(root, args[0], row, ...args.slice(1));
  if (!isEnd) f(k === "game" ? "Invited by" : "Sent by", "side", p.names);
  if (k === "chat")
    f(
      "Message",
      "value",
      null,
      48,
      "Use the English keyboard. Up to 48 characters.",
    );
  if (k === "reaction")
    f("Pigeon", "value", Object.fromEntries(reactions.map((n) => [n, n])));
  if (k === "draw")
    f("Sketch", "value", { cat: "Smiling cat", moon: "Moon and stars" });
  if (k === "tune")
    f("Notes", "value", null, 16, "Enter 2–16 notes using 1 through 8.");
  if (k === "game") f("Play to the finish", "value", games);
  f("Headline", "title");
  f("Caption", "sub", null, 62, "Use {left} or {right} for the cast names.");
  if (isEnd) {
    f("Button label", "label", null, 34);
    f("QR destination", "url", null, 70);
  }
}
function refresh() {
  $("cast").replaceChildren();
  field($("cast"), "Left", p.names, 0, null, 10);
  field($("cast"), "Right", p.names, 1, null, 10);
  $("cast").oninput = fields;
  for (const k of ["sound", "touch", "music"]) {
    $(k).checked = p[k];
    $(k).onchange = () => {
      p[k] = $(k).checked;
      edit();
    };
  }
  $("format").value = p.format;
  $("end").checked = !!p.outro;
  list();
  fields();
  update();
}
function load(project) {
  p = structuredClone(project);
  selected = 0;
  video.pause();
  $("result").hidden = true;
  if (JSON.stringify(p) === JSON.stringify(examples.facebook)) {
    timing = initial;
    rendered = JSON.stringify(p);
    video.src = "/sample.mp4";
    video.poster = "/cover.png";
  }
  refresh();
}
$("template").onchange = () => load(examples[$("template").value]);
$("format").onchange = () => {
  p.format = $("format").value;
  edit();
};
$("end").onchange = () => {
  p.outro = $("end").checked ? structuredClone(examples.facebook.outro) : null;
  selected = p.scenes.length - (p.outro ? 0 : 1);
  edit();
  refresh();
};
$("remove").onclick = () => {
  if (selected === p.scenes.length) p.outro = null;
  else p.scenes.splice(selected, 1);
  selected = Math.max(0, selected - 1);
  edit();
  refresh();
};
for (const [id, n] of [
  ["up", -1],
  ["down", 1],
])
  $(id).onclick = () => {
    const row = p.scenes.splice(selected, 1)[0];
    selected += n;
    p.scenes.splice(selected, 0, row);
    edit();
    fields();
  };
$("add").onclick = () => {
  $("choices").replaceChildren();
  for (const [kind, [value, title, sub]] of Object.entries(defaults)) {
    const b = card(
      kind,
      { value },
      kind === "game" ? "One game per film" : title,
    );
    const game = p.scenes.at(-1).kind === "game";
    b.disabled = game && kind === "game";
    b.onclick = () => {
      selected = p.scenes.length - (game ? 1 : 0);
      p.scenes.splice(selected, 0, {
        kind,
        value,
        title,
        sub,
        side: selected % 2,
      });
      $("picker").close();
      edit();
      fields();
    };
    $("choices").append(b);
  }
  $("picker").showModal();
};
$("close").onclick = () => $("picker").close();
$("open").onclick = () => $("file").click();
$("file").onchange = async (e) => {
  const file = e.target.files[0];
  e.target.value = "";
  if (!file) return;
  try {
    if (file.size > 32768) throw Error();
    const data = JSON.parse(await file.text());
    const r = await fetch("/validate", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(data),
    });
    if (!r.ok) {
      say((await r.json()).error, true);
      return;
    }
    $("template").value = "custom";
    load(data);
  } catch {
    say("Choose a studio project JSON file.", true);
  }
};
$("save").onclick = () => {
  const a = el("a");
  a.href = URL.createObjectURL(
    new Blob([JSON.stringify(p, null, 2)], { type: "application/json" }),
  );
  a.download = "birb-project.json";
  a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 5000);
};
async function render(mode) {
  document.querySelector(".bar").hidden = false;
  busy = true;
  const body = JSON.stringify(p);
  update();
  video.pause();
  $("result").hidden = true;
  say("Starting both simulators…");
  try {
    const res = await fetch("/" + mode, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body,
    });
    const { name, error } = await res.json();
    if (error) throw Error(error);
    for (;;) {
      await new Promise((resolve) => setTimeout(resolve, 350));
      const state = await (await fetch("/status")).json();
      if (state.name !== name) throw Error("A different tab started a render.");
      if (state.error) throw Error(state.error);
      $("progress").style.width = state.progress + "%";
      say(
        state.progress
          ? "Rendering · " + state.progress + "%"
          : "Running both Stickies…",
      );
      if (state.busy) continue;
      timing = state.timeline;
      rendered = body;
      video.poster = "/" + name + "/cover.png";
      video.src = "/" + name + "/film.mp4";
      if (mode === "export") {
        const result = $("result");
        result.replaceChildren();
        for (const [file, title] of Object.entries({
          "film.mp4": "Download MP4",
          "cover.png": "Cover",
          "project.json": "Project",
        })) {
          const a = el("a");
          a.href = "/" + name + "/" + file;
          a.download = "birb-" + file;
          a.textContent = title;
          result.append(a);
        }
        const note = el("small");
        note.textContent = "Saved in exports/" + name;
        result.append(el("br"), note);
        result.hidden = false;
      }
      break;
    }
    busy = false;
    update();
  } catch (e) {
    busy = false;
    update();
    say(e.message, true);
  } finally {
    document.querySelector(".bar").hidden = true;
    $("progress").style.width = "0%";
  }
}
$("preview").onclick = () => render("preview");
$("export").onclick = () => render("export");
const seek = $("seek");
$("play").onclick = video.onclick = () =>
  video.paused
    ? video.play().catch(() => say("Could not start playback.", true))
    : video.pause();
video.onplay = () => ($("play").textContent = "Pause");
video.onpause = () => ($("play").textContent = "Play");
video.onloadedmetadata = () => (seek.max = video.duration);
video.ontimeupdate = () => {
  seek.value = video.currentTime;
  $("elapsed").textContent = stamp(video.currentTime);
};
seek.max = video.duration || initial.total / 25;
seek.oninput = () => {
  video.currentTime = Number(seek.value);
};
$("mute").onclick = () => {
  video.muted = !video.muted;
};
video.onvolumechange = () =>
  ($("mute").textContent = video.muted ? "Unmute" : "Mute");
$("fullscreen").onclick = () =>
  video.requestFullscreen
    ? video.requestFullscreen()
    : video.webkitEnterFullscreen?.();
document.onfullscreenchange = () =>
  (video.controls = !!document.fullscreenElement);
refresh();
