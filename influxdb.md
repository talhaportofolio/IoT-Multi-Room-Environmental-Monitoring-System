1. PANEL GAUGE (Rata-rata/Status Saat Ini)
  A. Gauge Temperature

from(bucket: "telegraf")
  |> range(start: v.timeRangeStart, stop: v.timeRangeStop)
  |> filter(fn: (r) => r["_measurement"] == "sensor_dht")
  |> filter(fn: (r) => r["_field"] == "temperature")
  |> map(fn: (r) => ({ r with room:
      if r.topic == "talha/ruang1/sensor" then "Ruang Tamu"
      else if r.topic == "talha/ruang2/sensor" then "Ruang Tengah"
      else "Kamar"
  }))
  |> pivot(rowKey:["_time"], columnKey: ["room"], valueColumn: "_value")

  B. Gauge Humidity

from(bucket: "telegraf")
  |> range(start: v.timeRangeStart, stop: v.timeRangeStop)
  |> filter(fn: (r) => r["_measurement"] == "sensor_dht")
  |> filter(fn: (r) => r["_field"] == "humidity")
  |> map(fn: (r) => ({ r with room:
      if r.topic == "talha/ruang1/sensor" then "Ruang Tamu"
      else if r.topic == "talha/ruang2/sensor" then "Ruang Tengah"
      else "Kamar"
  }))
  |> pivot(rowKey:["_time"], columnKey: ["room"], valueColumn: "_value")

2. PANEL TIME SERIES (Grafik Garis)
  A. Time Series Temperature

from(bucket: "telegraf")
  |> range(start: v.timeRangeStart, stop: v.timeRangeStop)
  |> filter(fn: (r) => r["_measurement"] == "sensor_dht")
  |> filter(fn: (r) => r["_field"] == "temperature")
  |> map(fn: (r) => ({ r with room:
      if r.topic == "talha/ruang1/sensor" then "Ruang Tamu"
      else if r.topic == "talha/ruang2/sensor" then "Ruang Tengah"
      else "Kamar"
  }))
  |> pivot(rowKey:["_time"], columnKey: ["room"], valueColumn: "_value")

  B. Time Series Humidity

from(bucket: "telegraf")
  |> range(start: v.timeRangeStart, stop: v.timeRangeStop)
  |> filter(fn: (r) => r["_measurement"] == "sensor_dht")
  |> filter(fn: (r) => r["_field"] == "humidity")
  |> map(fn: (r) => ({ r with room:
      if r.topic == "talha/ruang1/sensor" then "Ruang Tamu"
      else if r.topic == "talha/ruang2/sensor" then "Ruang Tengah"
      else "Kamar"
  }))
  |> pivot(rowKey:["_time"], columnKey: ["room"], valueColumn: "_value")

Temperature - Per Ruangan
Ruang Tamu:

from(bucket: "telegraf")
  |> range(start: -5m)
  |> filter(fn: (r) => r["_measurement"] == "sensor_dht")
  |> filter(fn: (r) => r["_field"] == "temperature")
  |> filter(fn: (r) => r["topic"] == "talha/ruang1/sensor")
  |> last()


Ruang Tengah:

from(bucket: "telegraf")
  |> range(start: -5m)
  |> filter(fn: (r) => r["_measurement"] == "sensor_dht")
  |> filter(fn: (r) => r["_field"] == "temperature")
  |> filter(fn: (r) => r["topic"] == "talha/ruang2/sensor")
  |> last()


Kamar:

from(bucket: "telegraf")
  |> range(start: -5m)
  |> filter(fn: (r) => r["_measurement"] == "sensor_dht")
  |> filter(fn: (r) => r["_field"] == "temperature")
  |> filter(fn: (r) => r["topic"] == "talha/ruang3/sensor")
  |> last()

Humidity - Per Ruangan
  Ruang Tamu:

from(bucket: "telegraf")
  |> range(start: -5m)
  |> filter(fn: (r) => r["_measurement"] == "sensor_dht")
  |> filter(fn: (r) => r["_field"] == "humidity")
  |> filter(fn: (r) => r["topic"] == "talha/ruang1/sensor")
  |> last()


Ruang Tengah:

from(bucket: "telegraf")
  |> range(start: -5m)
  |> filter(fn: (r) => r["_measurement"] == "sensor_dht")
  |> filter(fn: (r) => r["_field"] == "humidity")
  |> filter(fn: (r) => r["topic"] == "talha/ruang2/sensor")
  |> last()


Kamar:

from(bucket: "telegraf")
  |> range(start: -5m)
  |> filter(fn: (r) => r["_measurement"] == "sensor_dht")
  |> filter(fn: (r) => r["_field"] == "humidity")
  |> filter(fn: (r) => r["topic"] == "talha/ruang3/sensor")
  |> last()
