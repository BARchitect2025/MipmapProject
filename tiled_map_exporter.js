const WORLD_TILE_SIZE = 0.2;
const ORIGIN_X = -1.0;
const ORIGIN_Y = 0.0;

const customMapFormat = {
	name: "Custom JSON output",
	extension: "json",

	write: function(map, fileName) {
		const out = {
			required_textures: [],
			required_sounds: {},
			colliders: [],
			tilemap: {
				tex_ID: map.property("tex_ID") || 0,
				shader_ID: map.property("shader_ID") || 0,
				tile_descriptors: [],
				tiles: []
			},
			pickups: []
		};

		const rawTextures = map.property("required_textures")

		if (rawTextures) {
			out.required_textures = rawTextures.split(",").map(s => s.trim());
		}

		const mapProps = map.properties();

		for (const key in mapProps) {
			if (key.startsWith("sound_")) {
				const soundKey = key.replace("sound_", "");
				out.required_sounds[soundKey] = mapProps[key];
			}
		}

		const toWorldX = (px) => ORIGIN_X + (px / map.tileWidth) * WORLD_TILE_SIZE;
		const toWorldY = (py) => ORIGIN_Y - (py / map.tileHeight) * WORLD_TILE_SIZE;
		const toWorldW = (pw) => (pw / map.tileWidth) * WORLD_TILE_SIZE;
		const toWorldH = (ph) => (ph / map.tileHeight) * WORLD_TILE_SIZE;

		if (map.tilesets.length > 0) {
			const ts = map.tilesets[0];
			const imgW = ts.imageWidth;
			const imgH = ts.imageHeight;
			const cols = Math.floor((imgW - 2 * ts.margin + ts.tileSpacing) / (ts.tileWidth + ts.tileSpacing));

			for (let id = 0; id < ts.tileCount; id++) {
				const col = id % cols;
				const row = Math.floor(id / cols);

				const pxX = ts.margin + col * (ts.tileWidth + ts.tileSpacing);
				const pxY = ts.margin + row * (ts.tileHeight + ts.tileSpacing);

				const u = Number((pxX / imgW).toFixed(6));
				const v = Number((1.0 - ((pxY + ts.tileHeight) / imgH)).toFixed(6));

				out.tilemap.tile_descriptors.push({
					u: u,
					v: v,
					tex_w: Number((ts.tileWidth / imgW).toFixed(6)),
					tex_h: Number((ts.tileHeight / imgH).toFixed(6)),
					tile_width: WORLD_TILE_SIZE,
					tile_height: WORLD_TILE_SIZE
				});
			}
		}

		for (let i = 0; i < map.layerCount; i++) {
			const layer = map.layerAt(i);

			if (layer.isTileLayer && layer.name === "tiles" && layer.visible) {
				const rect = layer.region().boundingRect;

				for (let y = rect.y; y < rect.y + rect.height; y++) {
					for (let x = rect.x; x < rect.x + rect.width; x++) {
						const cell = layer.cellAt(x, y);
						if (cell.tileId !== -1) {
							out.tilemap.tiles.push({
								tile_ID: cell.tileId,
								x: Number((ORIGIN_X + x * WORLD_TILE_SIZE).toFixed(6)),
								y: Number((ORIGIN_Y - (y + 1) * WORLD_TILE_SIZE).toFixed(6))
							});
						}
					}
				}
			}

			if (layer.isObjectLayer) {
				for (let j = 0; j < layer.objectCount; j++) {
					const obj = layer.objectAt(j);

					const h = toWorldH(obj.height);
					
					if (layer.name === "colliders") {
						out.colliders.push({
							x: Number(toWorldX(obj.x).toFixed(4)),
							y: Number((toWorldY(obj.y) - h).toFixed(4)),
							w: Number(toWorldW(obj.width).toFixed(4)),
							h: Number(h.toFixed(4))
						});
					} else if (layer.name === "pickups") {
						out.pickups.push({
							x: Number(toWorldX(obj.x).toFixed(4)),
							y: Number((toWorldY(obj.y) - h).toFixed(4)),
							w: Number(toWorldW(obj.width).toFixed(4)),
							h: Number(h.toFixed(4)),
							tex_ID: obj.property("tex_ID") ?? 1,
							shader_ID: obj.property("shader_ID") ?? 0,
							type: obj.property("type") || "COIN",
							chest_item: obj.property("chest_item") || "",
							blueprint_type: obj.property("blueprint_type") || "",
							amount: obj.property("amount") ?? 1,
							pickup_sound: obj.property("pickup_sound") || "coin_pickup"
						});
					}
				}
			}
		}

		const file = new TextFile(fileName, TextFile.WriteOnly);
		file.write(JSON.stringify(out, null, 4));
		file.commit();
	}
};

tiled.registerMapFormat("peppermint-json-map-format", customMapFormat);
