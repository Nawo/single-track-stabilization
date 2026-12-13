#ifndef WEBDASHBOARD_H
#define WEBDASHBOARD_H

#include <WebServer.h>
#include <WiFi.h>
#include <functional>

class WebDashboard
{
public:
	WebDashboard(uint16_t port = 80) : server(port), _pwm(0), _dir("cw"), _brake(false)
	{
	}

	void loop()
	{
		server.handleClient();
	}

	void begin()
	{
		server.begin();

		setupRoutes();
		Serial.println("WebDashboard server started");
	}

	int getPWM() const
	{
		return _pwm;
	}
	String getDirection() const
	{
		return _dir;
	}
	bool isBrakeOn() const
	{
		return _brake;
	}

	void setRPM(double val)
	{
		_rpm = val;
	}

private:
	WebServer server;
	int _pwm;
	String _dir;
	bool _brake;
	double _rpm;

	void setupRoutes()
	{
		server.on("/", HTTP_GET, [this]() { server.send(200, "text/html", buildPage()); });

		server.on("/set", HTTP_GET,
				  [this]()
				  {
					  if(server.hasArg("pwm"))
						  _pwm = server.arg("pwm").toInt();
					  if(server.hasArg("dir"))
						  _dir = server.arg("dir");
					  if(server.hasArg("brake"))
						  _brake = (server.arg("brake") == "on");
					  server.send(204); // No content
				  });

		server.on("/data", HTTP_GET,
				  [this]()
				  {
					  String json = "{\"rpm\":" + String(_rpm) + ",\"pwm\":" + String(_pwm) + ",\"dir\":\"" + _dir
									+ "\"" + ",\"brake\":" + String(_brake ? "true" : "false") + "}";
					  server.send(200, "application/json", json);
				  });
	}

	String buildPage()
	{
		return R"rawliteral(
<!DOCTYPE html><html><head><meta charset="UTF-8"><title>ESP32 Dashboard</title>
<style>
body { font-family: sans-serif; background: #f0f0f0; text-align: center; margin-top: 40px; }
input[type=number] { width: 80px; }
</style>
</head><body>
<h2>Kontrola Silnika</h2>
<p>RPM: <span id="rpm">0</span></p>
<label>PWM: </label>
<input type="number" min="0" max="100" value="0" id="pwm">
<button id="set_pwm">Akceptuj</button><br><br>

<label>Kierunek: </label>
<select id="dir">
  <option value="cw">CW</option>
  <option value="ccw">CCW</option>
</select><br><br>

<label>Hamulec: </label>
<input type="checkbox" id="brake"><br><br>

<script>
let pwmEditing = false;

document.getElementById("pwm").addEventListener("focus", () => pwmEditing = true);
document.getElementById("pwm").addEventListener("blur", () => pwmEditing = false);

function updateControls() {
  fetch("/data")
    .then(r => r.json())
    .then(d => {
      document.getElementById("rpm").textContent = d.rpm.toFixed(1);
      if(!pwmEditing) {
        document.getElementById("pwm").value = d.pwm;
      }
      document.getElementById("dir").value = d.dir;
      document.getElementById("brake").checked = d.brake;
    });
}
setInterval(updateControls, 500);

document.getElementById("set_pwm").onclick = () => {
  const val = document.getElementById("pwm").value;
  fetch(`/set?pwm=${val}`);
};
document.getElementById("dir").onchange = e => {
  fetch(`/set?dir=${e.target.value}`);
};
document.getElementById("brake").onchange = e => {
  fetch(`/set?brake=${e.target.checked ? "on" : "off"}`);
};
</script>
</body></html>
)rawliteral";
	}
};

#endif
