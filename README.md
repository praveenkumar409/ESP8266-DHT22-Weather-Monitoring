# ESP8266-DHT22-Weather-Monitoring

An IoT-based weather monitoring project that measures temperature and relative humidity using a DHT22 sensor connected to an ESP8266 NodeMCU. The ESP8266 sends the readings over Wi-Fi to ThingSpeak, where they can be viewed as cloud-based charts.

## Features

- Measures ambient temperature in degrees Celsius.
- Measures relative humidity in percent.
- Uses ESP8266 Wi-Fi connectivity to transmit sensor readings.
- Stores and visualizes readings in a ThingSpeak channel.
- Sends updates every 20 seconds.

## Hardware Required

- ESP8266 NodeMCU development board
- DHT22 temperature and humidity sensor
- Jumper wires
- USB cable and a 2.4 GHz Wi-Fi connection

## Circuit Connections

| DHT22 | ESP8266 NodeMCU |
|---|---|
| VCC | 3V3 |
| DATA | D4 (GPIO2) |
| GND | GND |

If you are using a bare 4-pin DHT22 sensor rather than a 3-pin module, identify the pins from its datasheet and add a 4.7 kΩ–10 kΩ pull-up resistor between DATA and VCC.

## ThingSpeak Setup

1. Sign in to [ThingSpeak](https://thingspeak.mathworks.com/).
2. Create a channel named **Weather Monitoring**.
3. Enable **Field 1** and name it **Temperature**.
4. Enable **Field 2** and name it **Humidity**.
5. Save the channel.
6. Open the channel's **API Keys** tab and copy its **Write API Key**.

## Arduino IDE Setup

1. Install the ESP8266 board package and select your NodeMCU board.
2. Install these libraries using Library Manager:
   - **DHT sensor library** by Adafruit
   - **Adafruit Unified Sensor**
3. Open `Weather_Monitoring.ino`.
4. Replace the three placeholders near the top of the sketch:
   - `YOUR_WIFI_NAME`
   - `YOUR_WIFI_PASSWORD`
   - `YOUR_WRITE_API_KEY`
5. Select the correct COM port and upload the sketch.
6. Open Serial Monitor at **115200 baud**.

> **Security:** Never commit your real Wi-Fi password or ThingSpeak Write API Key to a public repository. Keep the placeholders in the version uploaded to GitHub and enter your credentials only in your local copy.

## How It Works

1. The DHT22 measures temperature and humidity.
2. The ESP8266 reads the sensor values.
3. The ESP8266 connects to the configured Wi-Fi network.
4. It sends temperature to ThingSpeak Field 1 and humidity to Field 2 using an HTTP request.
5. ThingSpeak stores the readings and displays them in the channel's charts.

The sketch uses a 20-second update interval. ThingSpeak's free service generally enforces a minimum 15-second interval between channel updates.

## Repository Structure

```text
ESP8266-DHT22-Weather-Monitoring/
├── Weather_Monitoring.ino
├── README.md
├── LICENSE
├── thingspeak_temperature.jpg
├── thingspeak_humidity.jpg
├── thingspeak_temperature_humidity_heatmap.jpg
└── thingspeak_temoerature_humidity_correlation.jpg
```


## Project Status

The hardware and cloud data transmission were tested. The ESP8266 connected to Wi-Fi, the DHT22 produced temperature and humidity readings, and ThingSpeak returned HTTP **200 OK** with a non-zero entry ID during testing.

## Project Output

### Temperature Monitoring
![Temperature Dashboard](https://raw.githubusercontent.com/praveenkumar409/ESP8266-DHT22-Weather-Monitoring/main/thingspeak_temperature.jpg)

### Humidity Monitoring
![Humidity Dashboard](https://raw.githubusercontent.com/praveenkumar409/ESP8266-DHT22-Weather-Monitoring/main/thingspeak_humidity.jpg)

### Temperature and Humidity Heatmap
![Weather Heatmap](https://raw.githubusercontent.com/praveenkumar409/ESP8266-DHT22-Weather-Monitoring/main/thingspeak_temperature_humidity_heatmap.jpg)

### Temperature-Humidity Correlation
![Correlation Dashboard](https://raw.githubusercontent.com/praveenkumar409/ESP8266-DHT22-Weather-Monitoring/main/thingspeak_temoerature_humidity_correlation.jpg)
## Future Improvements

- Add an LCD or OLED to display live readings locally.
- Add a web dashboard for a more user-friendly display.
- Add pressure and rainfall sensors for expanded weather monitoring.
- Add data logging and threshold-based alerts.

## License

This project is licensed under the MIT License. See the `LICENSE` file.
