void setupWebHandlers() {
server.on("/", []() {
    String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0/css/all.min.css">
    <style>
        :root { --bg-color: #1e2128; --card-bg: #2d3139; --text-color: #e0e0e0; --accent: #ff7e5f; }
        body { font-family: 'Segoe UI', sans-serif; background: var(--bg-color); color: var(--text-color); margin: 0; padding: 20px; display: flex; flex-direction: column; align-items: center; }
        h2 { margin-bottom: 20px; font-weight: 500; }
        .container { width: 100%; max-width: 400px; }
        
        /* Card Style */
        .card { background: var(--card-bg); border-radius: 20px; padding: 20px; margin-bottom: 20px; box-shadow: 0 4px 15px rgba(0,0,0,0.3); text-align: center; }
        
        /* Relay Grid */
        .relay-grid { display: grid; grid-template-columns: repeat(4, 1fr); gap: 15px; margin-top: 10px; }
        .relay-item { display: flex; flex-direction: column; align-items: center; font-size: 10px; color: #888; }
        .btn-relay { width: 50px; height: 50px; border-radius: 50%; border: none; background: #444; color: white; font-size: 18px; margin-bottom: 5px; cursor: pointer; transition: 0.3s; }
        .btn-relay.active { background: #888; color: #fff; box-shadow: 0 0 10px rgba(255,255,255,0.2); }

        /* Color Picker Wheel simulation */
        .color-circle { width: 150px; height: 150px; border-radius: 50%; border: 15px solid; border-image: conic-gradient(red, yellow, lime, aqua, blue, magenta, red) 1; margin: 20px auto; display: flex; align-items: center; justify-content: center; position: relative; }
        .color-val { font-size: 14px; color: #aaa; }
        
        /* Sliders */
        .slider-container { margin-top: 20px; }
        input[type=range] { -webkit-appearance: none; width: 100%; background: #444; height: 4px; border-radius: 5px; outline: none; }
        input[type=range]::-webkit-slider-thumb { -webkit-appearance: none; width: 18px; height: 18px; background: white; border-radius: 50%; cursor: pointer; }
        
        .temp-bar { width: 100%; height: 40px; border-radius: 8px; background: linear-gradient(to right, #87CEEB, #FFFACD, #FF8C00); margin-top: 10px; }
        .icon-row { display: flex; justify-content: space-between; align-items: center; margin-top: 10px; font-size: 12px; color: #888; }
    </style>
</head>
<body>

<div class="container">
    <div style="display: flex; justify-content: space-between; width: 100%; align-items: center;">
        <h2 style="flex-grow: 1; text-align: center;">VinsRoom Controller</h2>
        <i class="fas fa-cog" style="font-size: 20px; color: #888;"></i>
    </div>

    <div class="card">
        <div class="relay-grid">
            <div class="relay-item"><button id="r0" class="btn-relay" onclick="cmd('relay',0)"><i class="fas fa-fan"></i></button>Kipas</div>
            <div class="relay-item"><button id="r1" class="btn-relay" onclick="cmd('relay',1)"><i class="fas fa-laptop"></i></button>Laptop</div>
            <div class="relay-item"><button id="r2" class="btn-relay" onclick="cmd('relay',2)"><i class="fas fa-desktop"></i></button>Monitor</div>
            <div class="relay-item"><button id="r3" class="btn-relay" onclick="cmd('relay',3)"><i class="fas fa-speaker"></i></button>Speaker</div>
            <div class="relay-item"><button id="r4" class="btn-relay" onclick="cmd('relay',4)"><i class="fas fa-lightbulb"></i></button>Lampu 1</div>
            <div class="relay-item"><button id="r5" class="btn-relay" onclick="cmd('relay',5)"><i class="fas fa-lightbulb"></i></button>Lampu 2</div>
            <div class="relay-item"><button id="r6" class="btn-relay" onclick="cmd('relay',6)"><i class="fas fa-plug"></i></button>Plug 1</div>
            <div class="relay-item"><button id="r7" class="btn-relay" onclick="cmd('relay',7)"><i class="fas fa-plug"></i></button>Plug 2</div>
        </div>
    </div>

    <div class="card">
        <div class="card-title">Led Strip</div>
        <input type="color" id="colorInput" style="display:none" onchange="updateColor(this.value)">
        <div class="color-picker-container" onclick="document.getElementById('colorInput').click()">
            <div class="color-wheel">
                <div class="color-inner">
                    <span class="hex-code" id="hexLabel">#FF7E5F</span>
                </div>
            </div>
        </div>
        
        <select onchange="cmd('anim', this.value)">
            <option value="0">Solid Color</option>
            <option value="1">Blink</option>
            <option value="2">Flash</option>
            <option value="3">Breathing</option>
            <option value="4">Fade In</option>
            <option value="5">Fade Out</option>
            <option value="8">Rainbow</option>
            <option value="12">Confetti</option>
            <option value="13">Sinelon</option>
            <option value="14">Juggle</option>
        </select>

        <div class="slider-box">
            <div class="icon-row">
                <i class="fas fa-sun"></i>
                <span>Brightness</span>
                <i class="fas fa-sun" style="font-size: 1.2em; color: orange;"></i>
            </div>
            <input type="range" min="0" max="255" value="150" oninput="cmd('brightStrip', this.value)">
        </div>
    </div>

<div class="card">
    <h3>Light Bar Control</h3>
    
    <div class="temp-bar" style="background: linear-gradient(to right, #87CEEB, #FFFACD, #FF4500); height:20px; border-radius:10px; margin-bottom:5px;"></div>
    <input type="range" min="0" max="255" value="128" oninput="cmd('temp', this.value)" style="width:100%">
    
    <p>Brightness</p>
    <input type="range" min="0" max="255" value="128" oninput="cmd('brightBar', this.value)" style="width:100%">
    
    <div style="margin-top: 15px; display: flex; align-items: center; justify-content: center; gap: 10px;">
        <span>Jumlah LED:</span>
        <input type="number" id="ledCountInput" value="10" style="width:50px; padding:5px; background:#444; color:white; border:none; border-radius:5px;">
        <button onclick="saveLedCount()" style="padding:5px 15px; background: #4CAF50; color:white; border:none; border-radius:5px; cursor:pointer;">SET</button>
    </div>

    <button id="barPowerBtn" class="btn-power" onclick="cmd('ledbarOn', 0)" style="width:100%; margin-top:20px;">
        <i class="fas fa-power-off"></i> POWER ON/OFF
    </button>
</div>

<script>
    function saveLedCount() {
        var val = document.getElementById('ledCountInput').value;
        cmd('setLedCount', val);
        alert("Jumlah LED disimpan: " + val);
    }
</script>

<script>
    function cmd(path, val) {
        // Mengirim perintah ke ESP32
        fetch('/' + path + '?v=' + val);
        
        // Logika visual untuk Relay
        if(path === 'relay') {
            document.getElementById('r'+val).classList.toggle('active');
        }
        
        // Logika visual untuk Power LED Bar
        // Kita asumsikan tombol Power LED Bar memiliki id="barPowerBtn"
        if(path === 'ledbarOn') {
            const btn = document.getElementById('barPowerBtn');
            if(btn) btn.classList.toggle('active');
        }
    }

    function updateColor(hex) {
        document.getElementById('hexLabel').innerText = hex.toUpperCase();
        fetch('/color?v=' + hex.replace('#',''));
    }
</script>
</body>
</html>
)rawliteral";
    server.send(200, "text/html", html);
  });

  // --- HANDLER RELAY ---
  server.on("/relay", []() {
    int n = server.arg("n").toInt();
    if(n >= 0 && n < 8) toggleRelay(n, !relayStates[n]);
    server.send(200, "text/plain", "OK");
  });

  // --- HANDLER LED STRIP ---
  server.on("/color", []() {
    setHexColor(server.arg("v"));
    server.send(200, "text/plain", "OK");
  });

  server.on("/anim", []() {
    currentAnimation = server.arg("v").toInt();
    server.send(200, "text/plain", "OK");
  });

  server.on("/brightStrip", []() {
    stripBrightness = server.arg("v").toInt();
    server.send(200, "text/plain", "OK");
  });

  // --- HANDLER LED BAR ---
server.on("/temp", []() {
    colorTemp = server.arg("v").toInt();
    updateBar();
    server.send(200);
});

  server.on("/brightBar", []() {
    if (server.hasArg("v")) {
      barBrightness = server.arg("v").toInt();
      updateBar();
    }
    server.send(200);
  });

  server.on("/ledbarOn", []() {
    barOn = !barOn;
    updateBar();
    server.send(200, "text/plain", barOn ? "ON" : "OFF");
  });

server.on("/setLedCount", []() {
    if (server.hasArg("v")) {
        barCountActive = server.arg("v").toInt();
        

        EEPROM.writeInt(0, barCountActive);
        EEPROM.commit(); 
        
        updateBar();
    }
    server.send(200, "text/plain", "Saved");
});
  
}