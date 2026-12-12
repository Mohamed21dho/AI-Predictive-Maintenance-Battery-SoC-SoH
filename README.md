# Battery SoC & SoH Estimation with Arduino and Machine Learning

My graduation project (BSc Computer Science, MSA University / University of Greenwich, 2025):
**AI-driven predictive maintenance for batteries using real-time sensor data.**

I built a rig that measures a Li-ion cell's voltage, current and temperature in real time, logged the data to CSV, and trained Random Forest, XGBoost and LSTM models to estimate **State of Charge (SoC)** and **State of Health (SoH)**.

<p align="center"><img src="hardware/rig_photo.jpg" width="420"></p>

## System architecture

<p align="center"><img src="hardware/system_architecture.png" width="650"></p>

## Hardware
- **Arduino Uno**: reads the sensors every second (`hardware/arduino_code.ino`)
- **MAX471** current sensor, **LM35** temperature sensor, **voltage divider** for the cell voltage
- **18650 Li-ion cell** with a DC fan as the load, **TP4056** charger, 16x2 LCD, and an LED warning below 2.5 V
- `hardware/logger.py` reads the serial port and saves every reading to a CSV

## Notebooks

| Notebook | What it does |
|---|---|
| `1_soc_battery1_rf_xgboost_lstm` | SoC of my battery (voltage-based and Coulomb counting) with Random Forest, XGBoost and LSTM |
| `2_soh_random_forest_nasa` | SoH on the NASA battery dataset (3-step windows) with Random Forest |
| `3_soh_xgboost_nasa` | SoH with XGBoost, and predictions for my battery |
| `4_soh_lstm_nasa` | SoH with an LSTM network |
| `5_soh_predict_my_battery` | Applying the trained SoH model to my own battery data |
| `6_battery2_coulomb_and_soh` | Coulomb counting, windowing and SoH prediction for a second battery |

## Cross-validation and tuning

A single 80/20 split gives one score that depends on which rows land in the test set. So the end of notebooks 1–4 also evaluates the models with:

- **K-Fold cross-validation**: 5 train/test rounds instead of one split
- **GroupKFold by battery** (NASA SoH): every battery is completely in train or in test, so the model is scored on batteries it has never seen
- **TimeSeriesSplit** (SoC): always train on the earlier part of the discharge and test on the later part
- **Hyperparameter tuning** with `RandomizedSearchCV`
- **Nested cross-validation** (XGBoost): an outer loop for scoring and an inner loop for tuning, so the test batteries are never used to pick parameters
- **K-Fold for the LSTM**, with the scaler fitted on the training fold only and early stopping on separate validation batteries

### What I learned from it

| SoH (NASA) | Single 80/20 split | 5-Fold, shuffled rows | 5-Fold, grouped by battery |
|---|---|---|---|
| Random Forest MAE | 1.39 | 1.39 | 5.70 (tuned: 5.26) |
| XGBoost MAE | 1.88 | 1.86 | 6.35 (nested-CV tuned: 5.29) |
| LSTM MAE | 4.04 | – | 6.08 |

The windows of one discharge cycle are almost identical and share the same SoH label. With a random split, windows from the same cycle end up in both train and test, so the score is optimistic. Grouping by battery gives the realistic error for a new battery, and tuning lowers it by about 8–17%. For SoC, the time-ordered split shows the same thing: R² ≈ 1.0 with shuffled rows, but much lower when the model has to predict the later part of the discharge.

## Data
- `kaggle_windowed_ws3_clean.csv`: NASA Li-ion battery aging data (via Kaggle), windowed into 3 readings
- `battery_health_dataset.csv`: the same NASA data with `battery_id`, used to group the K-Fold by battery
- `battery1_*.csv`, `sensor_data_battery2*.csv`: my own logged data from the Arduino rig

## Run
```bash
pip install pandas numpy scikit-learn xgboost tensorflow matplotlib
cd notebooks
jupyter notebook
```
