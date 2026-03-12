# 202603_XIAO_MR60BHA2_TETH_ELITE

XIAO ESP32-C6 + MR60BHA2 で取得した実測値（距離・呼吸数・心拍数）を ESP-NOW で LilyGO T-ETH-ELite に送り、Elite が有線LAN経由で server2 に HTTP POST する構成の作業フォルダです。

---

## 目的

最終目的は以下です。

- XIAO ESP32-C6 + MR60BHA2 で
  - 距離
  - 呼吸数
  - 心拍数
  を取得
- ESP-NOW で T-ETH-ELite に送信
- Elite が有線LANで server2 に HTTP POST
- 将来的に InfluxDB / Grafana に接続

---

## 成功確認済みの到達点

以下は実測成功済みです。

- XIAO ESP32-C6 で MR60BHA2 実測値取得成功
- XIAO → Elite の ESP-NOW 送信成功
- Elite → server2 の HTTP POST 成功
- server2 で MR60BHA2 実測値受信成功

server2 では以下のような実測例を確認済みです。

- distance: 40.18
- distance: 34.44
- breath: 0.0, 10.0, 7.0, 8.0, 17.0, 21.0
- heart: 72.0, 73.0, 79.0, 90.0, 94.0

---

## フォルダ構成

```text
202603_XIAO_MR60BHA2_TETH_ELITE/
├─ XIAO_MR60BHA2_ESPNow/
│  └─ XIAO_MR60BHA2_ESPNow.ino
├─ Elite_ESPNow_To_HTTP/
│  ├─ Elite_ESPNow_To_HTTP.ino
│  └─ utilities.h
├─ server2/
│  └─ app.py
├─ memo/
│  └─ 継承用メモ.txt
└─ README.md