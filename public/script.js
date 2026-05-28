let allCities = [];
let lastDestination = "Mumbai";
let lastRouteData = null;

window.onload = async () => {
  try {
    allCities = await fetch("/api/cities").then((response) => response.json());
  } catch (error) {
    allCities = [
      { name: "Delhi", state: "Delhi" },
      { name: "Mumbai", state: "Maharashtra" },
      { name: "Bangalore", state: "Karnataka" }
    ];
  }
  fillCities();
};

function fillCities() {
  const source = document.getElementById("source");
  const destination = document.getElementById("destination");

  source.innerHTML = "";
  destination.innerHTML = "";

  allCities.forEach((city) => {
    const icon = city.airport ? "&#9992;" : "&#127961;";
    const optionMarkup = `<option value="${city.name}">${icon} ${city.name}, ${city.state}</option>`;
    source.innerHTML += optionMarkup;
    destination.innerHTML += optionMarkup;
  });

  source.value = "Delhi";
  destination.value = "Bangalore";
}

function toggleMode() {
  document.body.classList.toggle("dark");
}

function scrollToSection(id) {
  document.getElementById(id)?.scrollIntoView({ behavior: "smooth" });
}

function openSearch(query) {
  window.open("https://www.google.com/search?q=" + encodeURIComponent(query), "_blank");
}

async function findRoute() {
  const source = document.getElementById("source").value;
  const destination = document.getElementById("destination").value;
  const type = document.getElementById("type").value;
  const budget = document.getElementById("budget").value || 0;

  if (source === destination) {
    alert("Source and destination cannot be same");
    return;
  }

  try {
    const response = await fetch(
      `/api/route?source=${encodeURIComponent(source)}&destination=${encodeURIComponent(destination)}&type=${type}&budget=${budget}`
    );
    const data = await response.json();

    if (!data.found) {
      alert("No route found for selected budget or city. Increase budget or change optimization.");
      return;
    }

    lastDestination = destination;
    lastRouteData = data;

    document.getElementById("result").style.display = "block";
    document.getElementById("distance").innerText = data.distance + " km";
    document.getElementById("time").innerText = data.time + " hrs";
    document.getElementById("cost").innerText = "\u20B9" + data.cost.toLocaleString("en-IN");
    document.getElementById("modes").innerText = data.modes;

    document.getElementById("bTravel").innerText = "\u20B9" + data.cost.toLocaleString("en-IN");
    document.getElementById("bHotel").innerText = "\u20B9" + data.hotelBudget.toLocaleString("en-IN");
    document.getElementById("bFood").innerText = "\u20B9" + data.foodBudget.toLocaleString("en-IN");
    document.getElementById("bLocal").innerText = "\u20B9" + data.localTransport.toLocaleString("en-IN");
    document.getElementById("bEmergency").innerText = "\u20B9" + data.emergencyFund.toLocaleString("en-IN");
    document.getElementById("bTotal").innerText = "\u20B9" + data.totalTripBudget.toLocaleString("en-IN");

    const route = document.getElementById("route");
    route.innerHTML = "";
    data.path.forEach((city, index) => {
      route.innerHTML += `<span class="city">&#128205; ${city}</span>`;
      if (index !== data.path.length - 1) {
        route.innerHTML += `<span class="arrow">&rarr;</span>`;
      }
    });

    const segments = document.getElementById("segments");
    segments.innerHTML = data.segments.map((segment) => `
      <div class="segment">
        <b>${modeIcon(segment.mode)} ${segment.from} &rarr; ${segment.to}</b>
        <p>${segment.mode} &bull; ${segment.distance} km &bull; ${segment.time} hrs &bull; \u20B9${segment.cost.toLocaleString("en-IN")}</p>
      </div>
    `).join("");

    document.getElementById("calc").innerText =
      `Graph optimized distance: ${data.distance} km | Approx average speed: ${Math.round(data.distance / Math.max(1, data.time))} km/hr`;

    loadWeather(destination);
    loadGoogleMap(source, destination);
    document.getElementById("result").scrollIntoView({ behavior: "smooth" });
  } catch (error) {
    alert("Unable to load route right now. Please make sure the local server is running.");
  }
}

function modeIcon(mode) {
  if (mode === "Flight") return "&#9992;";
  if (mode === "Train") return "&#128646;";
  if (mode === "Bus") return "&#128652;";
  return "&#128663;";
}

async function loadWeather(city) {
  try {
    const geo = await fetch(
      `https://geocoding-api.open-meteo.com/v1/search?name=${encodeURIComponent(city)}&count=1`
    ).then((response) => response.json());

    if (!geo.results) {
      document.getElementById("weather").innerText = "Weather not found.";
      return;
    }

    const lat = geo.results[0].latitude;
    const lon = geo.results[0].longitude;
    const weather = await fetch(
      `https://api.open-meteo.com/v1/forecast?latitude=${lat}&longitude=${lon}&current_weather=true`
    ).then((response) => response.json());

    document.getElementById("weather").innerText =
      `${city}: ${weather.current_weather.temperature}\u00B0C, wind ${weather.current_weather.windspeed} km/h`;
  } catch (error) {
    document.getElementById("weather").innerText = "Internet required for live weather.";
  }
}

function loadGoogleMap(source, destination) {
  const map = document.getElementById("map");
  map.innerHTML = `<iframe width="100%" height="100%" style="border:0" loading="lazy"
    src="https://www.google.com/maps?q=${encodeURIComponent(source + " to " + destination)}&output=embed"></iframe>`;
}

function openChat() {
  const panel = document.getElementById("chatPanel");
  panel.style.display = panel.style.display === "flex" ? "none" : "flex";
}

function sendChat() {
  const input = document.getElementById("chatInput");
  const message = input.value.trim();

  if (!message) {
    return;
  }

  addChat(message, "user");
  input.value = "";
  setTimeout(() => addChat(botReply(message), "bot"), 250);
}

document.addEventListener("keydown", (event) => {
  if (event.key === "Enter" && document.activeElement.id === "chatInput") {
    sendChat();
  }
});

function addChat(text, className) {
  const body = document.getElementById("chatBody");
  const message = document.createElement("div");
  message.className = className;
  message.textContent = text;
  body.appendChild(message);
  body.scrollTop = body.scrollHeight;
}

function botReply(query) {
  const normalizedQuery = query.toLowerCase();

  if (normalizedQuery.includes("algorithm") || normalizedQuery.includes("dijkstra")) {
    return "This project uses graph nodes as cities and weighted edges as routes. Dijkstra algorithm finds the minimum distance, time, or cost path.";
  }

  if (normalizedQuery.includes("budget")) {
    return lastRouteData
      ? `Your estimated total trip budget is \u20B9${lastRouteData.totalTripBudget.toLocaleString("en-IN")}. It includes travel, hotel, food, local transport and emergency fund.`
      : "Plan a route first, then I can calculate your full trip budget.";
  }

  if (normalizedQuery.includes("weather")) {
    return "Weather is loaded using the Open-Meteo API for your selected destination city.";
  }

  if (normalizedQuery.includes("map") || normalizedQuery.includes("distance")) {
    return "The map section shows an embedded Google Maps route preview for the selected trip.";
  }

  if (normalizedQuery.includes("best") || normalizedQuery.includes("route")) {
    return lastRouteData
      ? `Best route: ${lastRouteData.path.join(" -> ")}. Distance ${lastRouteData.distance} km, time ${lastRouteData.time} hrs, cost \u20B9${lastRouteData.cost}.`
      : "Select source and destination, then click Plan My Trip.";
  }

  return "I can help with route, budget, weather, distance, map, and algorithm explanation.";
}
