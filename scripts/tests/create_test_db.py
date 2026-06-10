import sqlite3
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
PROJECT_ROOT = SCRIPT_DIR.parent.parent
DB_DIR = PROJECT_ROOT / "db"
DB_PATH = DB_DIR / "test_antennas.db"

DB_DIR.mkdir(parents=True, exist_ok=True)

connection = sqlite3.connect(DB_PATH)
cursor = connection.cursor()

cursor.execute('''
CREATE TABLE IF NOT EXISTS antennas (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    operator TEXT,
    technology TEXT,
    latitude REAL,
    longitude REAL,
    cell_id TEXT
)
''')

cursor.execute('DELETE FROM antennas')

cursor.execute("""
    INSERT INTO antennas (operator, technology, latitude, longitude, cell_id)
    VALUES ('Orange', '4G', 43.6047, 1.4442, 'TOU-123')
""")

cursor.execute("""
    INSERT INTO antennas (operator, technology, latitude, longitude, cell_id)
    VALUES ('Free', '5G', 43.6050, 1.4450, 'TOU-456')
""")

connection.commit()
connection.close()

print(f"Test database successfully created")
