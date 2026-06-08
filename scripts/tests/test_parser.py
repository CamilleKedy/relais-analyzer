import sqlite3
from src.parser import validate_antenna
from src.parser import extract_and_clean, save_to_db


def test_validate_antenna_inside_toulouse():
    # valid position: TLS center (Place du Capitole)
    assert validate_antenna(43.604, 1.444) is True


def test_validate_antenna_outside_bounding_box():
    # Valid position: Paris
    assert validate_antenna(48.856, 2.352) is False


def test_validate_antenna_invalid_coordinates():
    # Incorrect position
    assert validate_antenna(95.0, 200.0) is False


def test_extract_and_clean_filtering():
    raw_data = [
        {"mcc": 208, "net": 10, "lat": 43.604, "lon": 1.444, "radio": "LTE"},  # Valid (TLS)
        {"mcc": 208, "net": 1, "lat": 48.856, "lon": 2.352, "radio": "UMTS"},  # Outside (Paris)
        {"mcc": 208, "net": 20, "lat": 95.0, "lon": 1.400, "radio": "GSM"},    # Aberrant
        {"mcc": 208, "net": 1, "radio": "LTE"}                                 # Missing key
    ]

    result = extract_and_clean(raw_data)
    assert len(result) == 1
    assert result[0]["radio"] == "LTE"
    assert result[0]["lat"] == 43.604


def test_save_to_db(tmp_path):
    db_file = tmp_path / "test_antennas.db"
    db_path = str(db_file)

    with sqlite3.connect(db_path) as connection:
        connection.execute(
        """
        CREATE TABLE antennas (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        operator TEXT,
        technology TEXT,
        latitude REAL,
        longitude REAL,
        cell_id INTEGER
        );
        """
        )

    mock_cleaned_data = [
        {"net": "01", "radio": "LTE", "lat": 43.60, "lon": 1.44, "cell": 123},
        {"net": "02", "radio": "NR", "lat": 43.65, "lon": 1.45, "cell": 456}
    ]

    save_to_db(db_path, mock_cleaned_data)

    with sqlite3.connect(db_path) as connection:
        cursor = connection.cursor()
        query = """SELECT COUNT(*) FROM antennas"""
        cursor.execute(query)
        count =  cursor.fetchone()[0]

    assert count == 2
