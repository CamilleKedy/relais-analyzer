import sqlite3

def validate_antenna(lat: float, lon: float) -> bool:
    """
        Check whether an antenna is inside TLS bounding box
    """
    # TLS bbox (values in degree °)
    LAT_MIN, LAT_MAX = 43.50, 43.68
    LON_MIN, LON_MAX = 1.30, 1.55

    if LAT_MIN <= lat <= LAT_MAX and LON_MIN <= lon <= LON_MAX:
        return True
    return False


def extract_and_clean(raw_data: list) -> list:
    """
        Extract TLS antenna among a raw list of antennas
    """
    cleaned_antennas = []

    for item in raw_data:
        lat = item.get("lat")
        lon = item.get("lon")

        if lat is None or lon is None:
            continue

        if validate_antenna(lat, lon):
            cleaned_antennas.append(item)

    return cleaned_antennas


def save_to_db(db_path: str, cleaned_antennas: list) -> None:
    """
        Format data and then insert them into database
    """
    antennas_tuple = [
        (
            a.get("net"),
            a.get("radio"),
            a.get("lat"),
            a.get("lon"),
            a.get("cell")
        )
        for a in cleaned_antennas
    ]

    with sqlite3.connect(db_path) as connection:
        cursor = connection.cursor()
        query = """
        INSERT INTO antennas (operator, technology, latitude, longitude, cell_id)
        VALUES (?, ?, ?, ?, ?);
        """
        cursor.executemany(query, antennas_tuple)
        connection.commit()
