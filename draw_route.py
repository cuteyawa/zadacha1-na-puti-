import argparse
import html
import math
from pathlib import Path
import re
import subprocess
import sys


def read_city(file):
    words = []
    for line in file.read_text(encoding="utf-8").splitlines():
        words.extend(line.split("#", 1)[0].split())
    n, m, a, c, b, close = map(int, words[:6])
    roads = []
    for i in range(m):
        u, v, time, opened = words[6 + 4*i:10 + 4*i]
        roads.append((int(u), int(v), time, int(opened)))
    return n, (a, c, b), close, roads


def get_routes(program, file):
    run = subprocess.run(
        [str(program.resolve()), str(file)],
        capture_output=True, text=True, encoding="utf-8",
    )
    if run.returncode:
        raise ValueError(run.stderr.strip() or "C++ программа завершилась с ошибкой.")
    routes = []
    for line in run.stdout.splitlines():
        if re.fullmatch(r"\d+( -> \d+)*", line):
            routes.append((list(map(int, line.split(" -> "))), ""))
        elif line.startswith("Маршрута через "):
            routes.append(([], line))
        elif line.startswith("Время поездки"):
            routes[-1] = (routes[-1][0], line)
    return routes


def point(p):
    return f"{p[0]:.1f} {p[1]:.1f}"


def towards(p, q, distance):
    dx, dy = q[0] - p[0], q[1] - p[1]
    length = math.hypot(dx, dy)
    if not length:
        return p
    return p[0] + distance * dx / length, p[1] + distance * dy / length


def edge_shape(u, v, pos, i, count):
    p, q = pos[u], pos[v]
    if u == v:
        x, y = p
        w = 34 + 14*i
        return (f"M {x-12} {y-16} C {x-w} {y-w-18} {x+w} {y-w-18} {x+12} {y-16}",
                (x, y-0.8*w-19))
    dx, dy = q[0] - p[0], q[1] - p[1]
    length = math.hypot(dx, dy)
    bend = (i - (count-1)/2) * 55
    if u > v:
        bend = -bend
    mid = ((p[0]+q[0])/2 - dy/length*bend, (p[1]+q[1])/2 + dx/length*bend)
    start = towards(p, mid, 21)
    end = towards(q, mid, 23)
    offset = -10 if bend < 0 else 10
    label = ((start[0]+2*mid[0]+end[0])/4 - dy/length*offset,
             (start[1]+2*mid[1]+end[1])/4 + dx/length*offset)
    return f"M {point(start)} Q {point(mid)} {point(end)}", label


def label(x, y, text, size, color, outline=False):
    style = ' paint-order="stroke" stroke="#fff" stroke-width="4"' if outline else ""
    return (f'<text x="{x:.1f}" y="{y:.1f}" font-size="{size}" fill="{color}"'
            f'{style}>{html.escape(text)}</text>')


def draw(n, stops, close, roads, routes, output):
    w, h = 620, 528
    radius = 158
    pos = {}
    groups = {}
    for v in range(1, n+1):
        angle = -math.pi/2 + 2*math.pi*(v-1)/n
        pos[v] = ((w/2 + radius*math.cos(angle), 263 + radius*math.sin(angle))
                  if n > 1 else (w/2, 263))
    for i, (u, v, time, opened) in enumerate(roads, 1):
        groups.setdefault(tuple(sorted((u, v))), []).append(i)
    colors = {"active": "#4b5c72", "closed": "#a05454", "route": "#13733a"}
    svg = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w*len(routes)}" height="{h}"'
        f' viewBox="0 0 {w*len(routes)} {h}" font-family="Arial,sans-serif" text-anchor="middle">',
        '<defs>',
    ]
    for kind, color in colors.items():
        svg.append(f'<marker id="{kind}" markerWidth="11" markerHeight="11" refX="9" refY="5"'
                   f' orient="auto" markerUnits="userSpaceOnUse">'
                   f'<path d="M 0 0 L 10 5 L 0 10 Z" fill="{color}"/></marker>')
    svg.append('</defs>')
    for j, (path, status) in enumerate(routes):
        blocked = close if j else 0
        best = {}
        for i, (u, v, time, opened) in enumerate(roads, 1):
            if opened and i != blocked:
                pair = (u, v)
                if pair not in best or float(time) < best[pair][0]:
                    best[pair] = (float(time), i)
        used = {best[pair][1] for pair in zip(path, path[1:])}
        title = f"После закрытия улицы №{close}" if j else "До дополнительного закрытия"
        svg.extend([
            f'<g transform="translate({j*w} 0)">',
            f'<rect x="4" y="4" width="{w-8}" height="{h-8}" rx="14" fill="#fff" stroke="#d6deea"/>',
            label(w/2, 34, title, 22, "#1a2a3c"),
            label(w/2, 61, f"Старт: {stops[0]}  ·  остановка: {stops[1]}  ·  финиш: {stops[2]}", 14, "#4b5c72"),
        ])
        labels = []
        order = sorted(range(1, len(roads)+1), key=lambda i: i in used)
        for i in order:
            u, v, time, opened = roads[i-1]
            group = groups[tuple(sorted((u, v)))]
            shape, (x, y) = edge_shape(u, v, pos, group.index(i), len(group))
            kind = "route" if i in used else "closed" if not opened or i == blocked else "active"
            dash = ' stroke-dasharray="6 4"' if kind == "closed" else ""
            svg.append(f'<path d="{shape}" fill="none" stroke="{colors[kind]}"'
                       f' stroke-width="{4 if kind == "route" else 1.6}"'
                       f' marker-end="url(#{kind})"{dash}/>')
            labels.append(label(x, y, f"№{i}: {time}", 12, colors[kind], True))
        svg.extend(labels)
        for v, (x, y) in pos.items():
            color = colors["route"] if v in path else "#4b5c72"
            fill = "#dcf4e3" if v in path else "#f0f4f9"
            svg.append(f'<circle cx="{x}" cy="{y}" r="20" fill="{fill}" stroke="{color}" stroke-width="2"/>')
            svg.append(label(x, y+5, str(v), 16, "#1a2a3c"))
        if path:
            summary = " → ".join(map(str, path))
            if len(summary) > 66:
                summary = " → ".join(map(str, path[:5])) + " → … → " + str(path[-1])
            svg.append(label(w/2, 453, summary, 16, colors["route"]))
        svg.append(label(w/2, 477, status, 15, "#1a2a3c"))
        svg.append(label(w/2, 506, "Зеленый: маршрут  ·  Пунктир: закрытая улица", 13, "#4b5c72"))
        svg.append('</g>')
    svg.append('</svg>')
    output.write_text("\n".join(svg), encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description="Рисует граф и маршрут из вывода C++ программы.")
    parser.add_argument("city", type=Path)
    parser.add_argument("--program", type=Path, default=Path("route"))
    parser.add_argument("--output", type=Path, default=Path("route.svg"))
    args = parser.parse_args()
    try:
        routes = get_routes(args.program, args.city)
        n, stops, close, roads = read_city(args.city)
        if len(routes) != (2 if close else 1) or any(not status for _, status in routes):
            raise ValueError("Не удалось прочитать вывод программы route.")
        draw(n, stops, close, roads, routes, args.output)
    except (OSError, ValueError, IndexError) as error:
        print(error, file=sys.stderr)
        return 1
    print(f"Рисунок сохранен: {args.output}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
