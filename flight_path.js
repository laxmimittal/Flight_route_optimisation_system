var flightPath = [
  [13.1986, 77.7066],
  [41.2753, 28.7519],
  [51.47, -0.4543],
  [43.6777, -79.6248],
  [33.9416, -118.409],
];
var sourceMarker = L.marker([13.1986, 77.7066]).addTo(map).bindPopup('Source: Bangalore');
var destMarker = L.marker([33.9416, -118.409]).addTo(map).bindPopup('Destination: Los Angeles');
var polyline = L.polyline(flightPath, {color: 'blue', weight: 4}).addTo(map);
map.fitBounds(polyline.getBounds());
