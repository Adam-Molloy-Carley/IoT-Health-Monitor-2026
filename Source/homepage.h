// To create literal strings stored in flash memory enclose your HTML code between 
// F(R"=====( HTML code here )=====");
// If you have 1 reading then you probably have 2 literal strings
// If you have 2 readings then you probably have 3 literal strings etc.

String homePagePart1 = F(R"=====(
    <!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <link rel="stylesheet" href="style.css">
  <title>Document</title>
  <style>
  body {
    background: linear-gradient(to bottom, black, black,black,black,black, black,black,black,green);
    min-height: 100vh;
  }
</style>
</head>
<body>

    <header>
        <h1>Health Monitoring Dashboard</h1>
        <p>ESP32 IoT Monitoring System</p>
    </header>

    <div class="container">

        <div class="box">
            <h2>Heart Rate</h2>
            <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3615431/charts/1?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=60&type=line&update=15"></iframe>
        </div>

        <div class="box">
            <h2>Blood Oxygen</h2>
            <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3615431/charts/2?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=60&type=line&update=15"></iframe>
        </div>

        <div class="box">
            <h2>Temperature</h2>
           <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3615431/charts/3?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=60&type=line&update=15"></iframe>
        </div>

        <div class="box">
            <h2>Humidity</h2>
            <iframe width="450" height="260" style="border: 1px solid #cccccc;" src="https://thingspeak.com/channels/3615431/charts/4?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=60&type=line&update=15"></iframe>
        </div>

    </div>

    <footer>
        <p>IoT Health Monitoring Project - 2026</p>
    </footer>

</body>
</html>
)=====");

String homePagePart2 = F(R"=====(
    * {
    font-family: Arial, Helvetica, sans-serif;
}

body {
    background: linear-gradient(to bottom, black, black, black, green);
    min-height: 100vh;
    margin: 0;
overflow-y: auto;
    overflow-x: hidden;
}

/* HEADER */
header {
    width: 100%;
    height: 100px;
    background-color: darkgreen;
    color: white;
    text-align: center;
    padding: 10px;
    box-sizing: border-box;
}

/* FOUR BOXES */
.container {
    display: flex;
    flex-wrap: wrap;
    justify-content: center;
    gap: 25px;
    width: 825px;
    margin: 30px auto;
}

.box {
    width: 500px;
    height: 300px;
    background-color: white;
    border-radius: 12px;
    padding: 15px;
    box-sizing: border-box;
    overflow: hidden;
    flex-shrink: 0;
}

.box h2 {
    text-align: center;
}

.box iframe {
    width: 100%;
    height: 220px;
    border: none;
}

footer {
    width: 100%;
    height: 60px;
    background-color: darkgreen;
    color: white;
    text-align: center;
    padding: 5px;
    box-sizing: border-box;
})=====");
