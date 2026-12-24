export function parseSensorLine(text) {
  if (!text || typeof text !== 'string') {
    return null
  }

  const normalized = text.replace(/\r?\n/g, '').trim()
  const match = normalized.match(/T:(-?\d+),H:(-?\d+)%,L:(-?\d+)\s*lx,AirQ:(-?\d+)%,CO:(-?\d+)\s*ppm/i)

  if (!match) {
    return null
  }

  return {
    temperature: Number(match[1]),
    humidity: Number(match[2]),
    lightIntensity: Number(match[3]),
    airQuality: Number(match[4]),
    carbonMonoxide: Number(match[5])
  }
}

export function buildSensorPayload(sensorData, extra = {}) {
  return {
    timestamp: Date.now(),
    temperature: Number(sensorData.temperature || 0),
    humidity: Number(sensorData.humidity || 0),
    lightIntensity: Number(sensorData.lightIntensity || 0),
    airQuality: Number(sensorData.airQuality || 0),
    carbonMonoxide: Number(sensorData.carbonMonoxide || 0),
    ...extra
  }
}
