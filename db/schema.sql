CREATE TABLE IF NOT EXISTS antennas (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    operator TEXT NOT NULL,
    technology TEXT NOT NULL, -- '2G', '3G', '4G', '5G'
    latitude REAL NOT NULL,
    longitude REAL NOT NULL,
    cell_id INTEGER,          -- Unique cell id (API data)
    created_at TEXT DEFAULT CURRENT_TIMESTAMP
);

CREATE INDEX IF NOT EXISTS idx_antennas_operator_tech
ON antennas (operator, technology);
