#!/usr/bin/env python3
"""Generates one site per game (web/games.json) into web/dist/<site>/: page, manifest, icons, service
worker and a copy of the engine. Run by web/build.sh. Usage: make_pages.py <root> <build id>
Each site is published to the GitHub repo of the same name by web/deploy.sh."""
import json, os, shutil, sys

root, build_id = sys.argv[1], sys.argv[2]
web = os.path.join(root, 'web')
dist = os.path.join(web, 'dist')
template = open(os.path.join(web, 'index.html'), encoding='utf-8').read()
sw_template = open(os.path.join(web, 'sw.js'), encoding='utf-8').read()

for g in json.load(open(os.path.join(web, 'games.json'), encoding='utf-8')):
    site = os.path.join(dist, g['site'])
    out = os.path.join(site, g['dir'])
    os.makedirs(out, exist_ok=True)
    for f in ('s1fs2a.js', 's1fs2a.wasm', 'launcher.js'):  # each site carries its own engine copy
        shutil.copy(os.path.join(dist, f), site)
    engine = '../' * (len([p for p in g['dir'].split('/') if p]))  # path from the page to the engine files
    game = dict(g['game'], id=g['id'], enginePath=engine)

    page = (template.replace('__TITLE__', g['title']).replace('__SHORT_TITLE__', g['shortTitle'])
            .replace('__SETUP_TEXT__', g['setupText']).replace('__ENGINE_PATH__', engine)
            .replace('__GAME_JSON__', json.dumps(game)))
    open(os.path.join(out, 'index.html'), 'w', encoding='utf-8').write(page)

    for n in (180, 192, 512):
        shutil.copy(os.path.join(root, g['icons'], f'icon-{n}.png'), out)

    json.dump({
        'name': g['title'], 'short_name': g['shortTitle'], 'start_url': './index.html', 'scope': './',
        'display': 'fullscreen', 'orientation': 'landscape', 'background_color': '#000000', 'theme_color': '#000000',
        'icons': [{'src': f'icon-{n}.png', 'sizes': f'{n}x{n}', 'type': 'image/png'} for n in (192, 512)],
    }, open(os.path.join(out, 'manifest.json'), 'w', encoding='utf-8'), indent=2)

    files = ['./', 'index.html', 'manifest.json', 'icon-180.png', 'icon-192.png', 'icon-512.png',
             engine + 'launcher.js', engine + 's1fs2a.js', engine + 's1fs2a.wasm']
    sw = (sw_template.replace('__CACHE_PREFIX__', g['id']).replace('__BUILD_ID__', build_id)
          .replace('__FILES__', json.dumps(files)))
    open(os.path.join(out, 'sw.js'), 'w', encoding='utf-8').write(sw)
    print(f"  site: {g['title']} -> dist/{g['site']}/{g['dir']}")

for f in ('s1fs2a.js', 's1fs2a.wasm', 'launcher.js'):
    os.remove(os.path.join(dist, f))
