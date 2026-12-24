import { buildSensorPayload } from './sensor-parser.js'

let initMqtt = () => {}
let connectMqtt = () => false
let publishMqtt = () => false
let disconnectMqtt = () => {}
let isMqttConnected = () => false
let stopMqttEventLoop = () => {}
let onMqttEvent = () => {}

// #ifdef APP-PLUS
import {
  initMqtt as initMqttNative,
  connectMqtt as connectMqttNative,
  publishMqtt as publishMqttNative,
  disconnectMqtt as disconnectMqttNative,
  isMqttConnected as isMqttConnectedNative,
  stopMqttEventLoop as stopMqttEventLoopNative,
  onMqttEvent as onMqttEventNative
} from '@/uni_modules/uni-mqtt-tcp'

initMqtt = initMqttNative
connectMqtt = connectMqttNative
publishMqtt = publishMqttNative
disconnectMqtt = disconnectMqttNative
isMqttConnected = isMqttConnectedNative
stopMqttEventLoop = stopMqttEventLoopNative
onMqttEvent = onMqttEventNative
// #endif

const MQTT_CONFIG = {
  host: 'lbsmqtt.airm2m.com',
  port: 1884,
  username: 'user',
  password: 'password',
  publishTopic: '{YOUR_DEVICE_ID}/up',
  subscribeTopic: '{YOUR_DEVICE_ID}/down',
  keepAlive: 60,
  connectionTimeout: 30,
  autoReconnect: true,
  cleanSession: true,
  publishInterval: 10000
}

class AndroidTcpMqttService {
  constructor() {
    this.timer = null
    this.eventCallback = null
    this.config = { ...MQTT_CONFIG }
    this.pluginReady = false
    this.pluginErrorMessage = ''
  }

  init(customConfig = {}) {
    const mergedConfig = {
      ...MQTT_CONFIG,
      ...customConfig
    }

    this.config = this.normalizeConfig(mergedConfig)

    // #ifndef APP-PLUS
    this.pluginReady = false
    this.pluginErrorMessage = '当前不是 Android App 运行环境，TCP MQTT 仅支持在 App 安装包或自定义基座中使用'
    return false
    // #endif

    try {
      initMqtt({
        host: this.config.host,
        port: this.config.port,
        username: this.config.username,
        password: this.config.password,
        subscribeTopic: this.config.subscribeTopic,
        keepAlive: this.config.keepAlive,
        connectionTimeout: this.config.connectionTimeout,
        autoReconnect: this.config.autoReconnect,
        cleanSession: this.config.cleanSession,
        clientId: this.config.clientId || `android_${Date.now()}`
      })

      onMqttEvent((raw) => {
        let event = {
          type: 'event',
          topic: '',
          payload: '',
          message: ''
        }

        try {
          const parsed = typeof raw === 'string' ? JSON.parse(raw) : raw
          event = {
            type: parsed && parsed.type ? parsed.type : 'event',
            topic: parsed && parsed.topic ? String(parsed.topic) : '',
            payload: parsed && parsed.payload ? String(parsed.payload) : '',
            message: parsed && parsed.message ? String(parsed.message) : ''
          }
        } catch (error) {
          event = {
            type: 'error',
            topic: '',
            payload: typeof raw === 'string' ? raw : JSON.stringify(raw || {}),
            message: error && error.message ? `事件 JSON 解析失败: ${error.message}` : '事件 JSON 解析失败'
          }
        }

        if (typeof this.eventCallback === 'function') {
          this.eventCallback(event)
        }
      })

      this.pluginReady = true
      this.pluginErrorMessage = ''
      return true
    } catch (error) {
      this.pluginReady = false
      this.pluginErrorMessage = error && error.message
        ? error.message
        : 'UTS 插件不可用，请使用自定义基座或云打包'
      return false
    }
  }

  onEvent(callback) {
    this.eventCallback = callback
  }

  connect() {
    if (!this.pluginReady) {
      throw new Error(this.pluginErrorMessage || 'UTS 插件不可用，请使用自定义基座或云打包')
    }
    return connectMqtt()
  }

  getConfig() {
    return {
      ...this.config
    }
  }

  disconnect() {
    this.stopAutoPublish()
    if (this.pluginReady) {
      disconnectMqtt()
      stopMqttEventLoop()
    }
  }

  isConnected() {
    if (!this.pluginReady) {
      return false
    }
    return isMqttConnected()
  }

  publishSensorData(sensorData, extra = {}) {
    if (!this.pluginReady) {
      throw new Error(this.pluginErrorMessage || 'UTS 插件不可用，请使用自定义基座或云打包')
    }

    const payload = buildSensorPayload(sensorData, extra)
    const success = publishMqtt({
      topic: this.config.publishTopic,
      payload: JSON.stringify(payload),
      qos: 1,
      retained: false
    })

    if (!success) {
      throw new Error('MQTT 未连接')
    }

    return payload
  }

  startAutoPublish(getSensorData, extra = {}) {
    if (!this.pluginReady) {
      throw new Error(this.pluginErrorMessage || 'UTS 插件不可用，请使用自定义基座或云打包')
    }

    this.stopAutoPublish()
    this.timer = setInterval(() => {
      try {
        if (!this.isConnected()) {
          return
        }

        const sensorData = typeof getSensorData === 'function' ? getSensorData() : null
        if (!sensorData) {
          return
        }

        this.publishSensorData(sensorData, extra)
      } catch (error) {
        if (typeof this.eventCallback === 'function') {
          this.eventCallback({
            type: 'error',
            message: error.message || '定时发布失败'
          })
        }
      }
    }, this.config.publishInterval)
  }

  stopAutoPublish() {
    if (this.timer) {
      clearInterval(this.timer)
      this.timer = null
    }
  }

  getPluginStatus() {
    return {
      ready: this.pluginReady,
      message: this.pluginErrorMessage
    }
  }

  normalizeConfig(inputConfig) {
    const config = {
      ...inputConfig
    }

    const rawHost = String(config.host || '').trim()
    const match = rawHost.match(/^(tcp:\/\/)?([^:\/]+)(?::(\d+))?$/i)

    if (match) {
      config.host = match[2]
      if (match[3]) {
        config.port = Number(match[3])
      }
    } else {
      config.host = rawHost.replace(/^tcp:\/\//i, '')
    }

    config.port = Number(config.port || MQTT_CONFIG.port)
    return config
  }
}

export default new AndroidTcpMqttService()
