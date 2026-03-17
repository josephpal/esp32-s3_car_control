#include "Arduino.h"

static const char PROGMEM INDEX_HTML[] = R"rawliteral(
<html>
  <head>
    <title>ESP32-CAM Robot</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
      body { font-family: Arial; text-align: center; margin:0px auto; padding-top: 30px;}
      table { margin-left: auto; margin-right: auto; }
      td { padding: 8 px; }

      .button {
        background-color: #2f4468;
        border: none;
        color: white;
        padding: 10px 20px;
        font-size: 18px;
        margin: 6px 3px;
        cursor: pointer;
        user-select: none;
        -webkit-tap-highlight-color: rgba(0,0,0,0);
      }

      /* Container für Video + Overlay */
      .video-container {
        position: relative;
        display: inline-block;
      }

      img {
        width: auto;
        max-width: 100%;
        height: auto;
      }

      /* Frame Counter Overlay */
      #frameCounter {
        position: absolute;
        top: 10px;
        left: 10px;
        background: rgba(0,0,0,0.6);
        color: #00ff00;
        padding: 6px 10px;
        font-size: 16px;
        border-radius: 5px;
        font-family: monospace;
      }
    </style>
  </head>

  <body>
    <h1>ESP32-CAM Robot</h1>

    <div class="video-container">
        <img src="" id="photo" >
        <div id="frameCounter">Frames: 0 | FPS: 0</div>
    </div>

    <table>
      <tr><td colspan="3" align="center">
        <button class="button"
          onmousedown="toggleCheckbox('forward');"
          ontouchstart="toggleCheckbox('forward');"
          onmouseup="toggleCheckbox('stop');"
          ontouchend="toggleCheckbox('stop');">Forward</button>
      </td></tr>

      <tr>
        <td align="center">
          <button class="button"
            onmousedown="toggleCheckbox('left');"
            ontouchstart="toggleCheckbox('left');"
            onmouseup="toggleCheckbox('stop');"
            ontouchend="toggleCheckbox('stop');">Left</button>
        </td>

        <td align="center">
          <button class="button"
            onmousedown="toggleCheckbox('stop');"
            ontouchstart="toggleCheckbox('stop');">Stop</button>
        </td>

        <td align="center">
          <button class="button"
            onmousedown="toggleCheckbox('right');"
            ontouchstart="toggleCheckbox('right');"
            onmouseup="toggleCheckbox('stop');"
            ontouchend="toggleCheckbox('stop');">Right</button>
        </td>
      </tr>

      <tr><td colspan="3" align="center">
        <button class="button"
          onmousedown="toggleCheckbox('backward');"
          ontouchstart="toggleCheckbox('backward');"
          onmouseup="toggleCheckbox('stop');"
          ontouchend="toggleCheckbox('stop');">Backward</button>
      </td></tr>
    </table>

    <script>
    function toggleCheckbox(x) {
        var xhr = new XMLHttpRequest();
        xhr.open("GET", "/action?go=" + x, true);
        xhr.send();
    }

    window.onload = function() {

        const img = document.getElementById("photo");
        const counter = document.getElementById("frameCounter");

        // Stream URL setzen
        img.src = window.location.href.slice(0, -1) + ":81/stream"; 
        // window.location.href.replace(/\/$/, "") + ":81/stream";

        // ===== Frame Counter =====
        let frameCount = 0;
        let lastTime = performance.now();
        let fps = 0;

        // Polling statt onload (mobile kompatibel)
        setInterval(() => {

            // Wenn Bild Daten hat → neuer Frame angekommen
            if (img.complete && img.naturalWidth > 0) {
                frames++;
            }

            let now = performance.now();
            let delta = now - lastTime;

            if (delta >= 1000) {
                fps = frames;
                frames = 0;
                lastTime = now;

                counter.innerHTML = "FPS: " + fps;
            }

        }, 100); // 10x pro Sekunde prüfen
    };

    </script>

  </body>
</html>
)rawliteral";