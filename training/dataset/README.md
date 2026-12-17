# Dataset: ETL8G (handwritten, 160 writers, includes all 46 hiragana)

1. Read the terms and download ETL8G: https://etlcdb.db.aist.go.jp/ (a registration form may be required).
2. Unzip into `training/dataset/etl8g/` (files named `ETL8G_01` …).
3. `make data ETL=training/dataset/etl8g`

Terms (check the current version yourself): AIST keeps copyright, use is free, **do not redistribute the
data**, and cite "ETL Character Database" (Electrotechnical Laboratory, Japanese Technical Committee for
OCR, 1973-1984) if you publish. That is why the data is not in this project; keep it out of git.
Record format: https://etlcdb.db.aist.go.jp/etlcdb/etln/form_e8g.htm

The split is by writer (70/15/15), so test accuracy is on people the model never saw.
