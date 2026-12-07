# import json
# from pathlib import Path
# import numpy as np

# csv_folder = Path("./sauvegarde/csv")
# json_folder = Path("./sauvegarde/json")


# def import_data():
#     data_csv = []
#     data_json = []

#     if csv_folder.exists():
#         for file in csv_folder.glob("*.csv"):
#             tableau = np.genfromtxt(file, delimiter=",", skip_header=1)
#             data_csv.append(tableau)

#     if json_folder.exists():
#         for file in json_folder.glob("*.json"):
#             f = file.open("r", encoding="utf-8")
#             data = json.load(f)
#             f.close()
#             data_json.append(data)

#     return data_csv, data_json


# json_data, csv_data = import_data()

# print(f"json_data = {json_data}")
# print(f"csv_data = {csv_data}")

import json
from pathlib import Path
import numpy as np
import pandas as pd

csv_folder = Path("./sauvegarde/csv")
json_folder = Path("./sauvegarde/json")


def import_data():
    data_csv = []
    data_json = []

    if csv_folder.exists():
        for file in csv_folder.glob("*.csv"):
            tableau = np.genfromtxt(file, delimiter=",", skip_header=1)
            data_csv.append(tableau)

    if json_folder.exists():
        for file in json_folder.glob("*.json"):
            f = file.open("r", encoding="utf-8")
            data = json.load(f)
            f.close()
            data_json.append(data)

    return data_csv, data_json


csv_results, json_results = import_data()

# Display CSV arrays as clean tables
print("=== CSV TABLES ===")
for index, array in enumerate(csv_results, start=1):
    print(f"\n--- CSV File #{index} ---")
    df_csv = pd.DataFrame(array)
    print(df_csv.to_string(index=False))

# Display JSON data as clean tables
print("\n=== JSON TABLES ===")
for index, item in enumerate(json_results, start=1):
    print(f"\n--- JSON File #{index} ---")
    # Works best if JSON is a list of dictionaries or a dictionary
    df_json = pd.json_normalize(item)
    print(df_json.to_string(index=False))
