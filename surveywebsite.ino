#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "RAM_Server";
const char* password = "12345678";

ESP8266WebServer server(80);

bool isAuthenticated = false;

/* -------------------- LOGIN PAGE -------------------- */
void handleRoot() {

  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <title>ESP8266 Login</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
      body { font-family: Arial; background: linear-gradient(135deg,#667eea,#764ba2);
             display:flex; justify-content:center; align-items:center; height:100vh; }
      .login-box { background:white; padding:25px; border-radius:10px; width:300px; text-align:center; }
      input { width:100%; padding:10px; margin:8px 0; }
      input[type=submit] { background:#667eea; color:white; border:none; cursor:pointer; }
    </style>
  </head>
  <body>
    <div class="login-box">
      <h2>Login</h2>
      <form action="/login" method="POST">
        <input type="text" name="username" placeholder="Username" required>
        <input type="password" name="password" placeholder="Password" required>
        <input type="submit" value="Login">
      </form>
    </div>
  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

/* -------------------- LOGIN HANDLER -------------------- */
void handleLogin() {

  if (server.hasArg("username") && server.hasArg("password")) {

    if (server.arg("username") == "admin" && server.arg("password") == "1234") {
      isAuthenticated = true;
      server.sendHeader("Location", "/portfolio");
      server.send(303);
    } else {
      server.send(200, "text/html",
        "<h2 style='color:red;text-align:center;'>Login Failed</h2><center><a href='/'>Try Again</a></center>");
    }
  } else {
    server.send(400, "text/html", "Bad Request");
  }
}

/* -------------------- PORTFOLIO PAGE -------------------- */
void handlePortfolio() {

  if (!isAuthenticated) {
    server.sendHeader("Location", "/");
    server.send(303);
    return;
  }

  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
  <title>My Portfolio</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
  body { font-family:Arial; background:linear-gradient(120deg,#ff6ec4,#7873f5);
         color:white; text-align:center; padding:50px; }
  a { color:white; display:block; margin:15px; font-size:18px; }
  </style>
  </head>
  <body>
    <h1>My Portfolio</h1>
    <p>IoT Developer | Web Designer</p>
    <a href="/survey">Go to Survey Form</a>
    <a href="/">Logout</a>
  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

/* -------------------- SURVEY PAGE -------------------- */
void handleSurvey() {

  if (!isAuthenticated) {
    server.sendHeader("Location", "/");
    server.send(303);
    return;
  }

  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
  <title>Survey Form</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
  body { font-family:Arial; background:#f2f2f2; padding:20px; }
  form { background:white; padding:20px; border-radius:10px; max-width:600px; margin:auto; }
  input, select, textarea { width:100%; padding:8px; margin:8px 0; }
  button { padding:10px; background:#667eea; color:white; border:none; width:100%; }
  </style>
  </head>
  <body>
  <h2 style="text-align:center;">Community Survey</h2>
  <form action="/submitSurvey" method="POST">

    <h3>Personal Info</h3>
    <input type="text" name="fullname" placeholder="Full Name" required>
    <input type="number" name="age" placeholder="Age">
    <input type="email" name="email" placeholder="Email">

    <h3>Education</h3>
    <select name="education">
      <option>High School</option>
      <option>Bachelor's</option>
      <option>Master's</option>
      <option>Doctorate</option>
    </select>

    <h3>Occupation</h3>
    <input type="text" name="occupation" placeholder="Occupation">

    <h3>Medical History</h3>
    <textarea name="medical" placeholder="Any medical conditions"></textarea>

    <button type="submit">Submit Survey</button>
  </form>
  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

/* -------------------- SURVEY SUBMIT HANDLER -------------------- */
void handleSubmitSurvey() {

  if (!isAuthenticated) {
    server.sendHeader("Location", "/");
    server.send(303);
    return;
  }

  String name = server.arg("fullname");
  String age = server.arg("age");
  String occupation = server.arg("occupation");

  String response = "<h2>Thank You, " + name + "!</h2>";
  response += "<p>Age: " + age + "</p>";
  response += "<p>Occupation: " + occupation + "</p>";
  response += "<a href='/portfolio'>Back to Portfolio</a>";

  server.send(200, "text/html", response);
}

/* -------------------- SETUP -------------------- */
void setup() {

  WiFi.softAP(ssid, password);

  server.on("/", handleRoot);
  server.on("/login", HTTP_POST, handleLogin);
  server.on("/portfolio", handlePortfolio);
  server.on("/survey", handleSurvey);
  server.on("/submitSurvey", HTTP_POST, handleSubmitSurvey);

  server.begin();
}

/* -------------------- LOOP -------------------- */
void loop() {
  server.handleClient();
}
