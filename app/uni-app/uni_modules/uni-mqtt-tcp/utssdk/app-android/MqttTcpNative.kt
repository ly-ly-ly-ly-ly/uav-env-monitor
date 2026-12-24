package uts.sdk.modules.uniMqttTcp

import org.eclipse.paho.client.mqttv3.IMqttDeliveryToken
import org.eclipse.paho.client.mqttv3.MqttCallbackExtended
import org.eclipse.paho.client.mqttv3.MqttClient
import org.eclipse.paho.client.mqttv3.MqttConnectOptions
import org.eclipse.paho.client.mqttv3.MqttMessage
import org.eclipse.paho.client.mqttv3.persist.MemoryPersistence
import java.nio.charset.StandardCharsets
import java.util.concurrent.ConcurrentLinkedQueue
import java.util.concurrent.Executors
import io.dcloud.uts.console

object MqttTcpNative {
  private val worker = Executors.newSingleThreadExecutor()
  private val eventQueue = ConcurrentLinkedQueue<String>()
  private var mqttClient: MqttClient? = null
  private var subscribeTopic: String = ""

  fun connect(
    host: String,
    port: Int,
    clientId: String,
    username: String?,
    password: String?,
    subscribeTopicValue: String?,
    cleanSession: Boolean,
    keepAlive: Int,
    connectionTimeout: Int,
    autoReconnect: Boolean
  ) {
    worker.execute {
      try {
        pushEvent("connecting", message = "开始连接")
        subscribeTopic = subscribeTopicValue ?: ""

        closeClientQuietly()

        val uri = "tcp://${host}:${port}"
        val client = MqttClient(uri, clientId, MemoryPersistence())
        client.setCallback(object : MqttCallbackExtended {
          override fun connectComplete(reconnect: Boolean, serverURI: String?) {
            val eventType = if (reconnect) "reconnected" else "connected"
            pushEvent(eventType, message = serverURI ?: uri)
            if (subscribeTopic.isNotEmpty()) {
              try {
                client.subscribe(subscribeTopic, 1)
                pushEvent("subscribed", topic = subscribeTopic, message = "订阅成功")
              } catch (e: Exception) {
                pushEvent("error", topic = subscribeTopic, message = e.message ?: "订阅失败")
              }
            }
          }

          override fun connectionLost(cause: Throwable?) {
            pushEvent("disconnected", message = cause?.message ?: "连接丢失")
          }

          override fun messageArrived(topic: String?, message: MqttMessage?) {
            pushEvent(
              "message",
              topic = topic ?: "",
              payload = message?.toString() ?: "",
              message = "收到下行消息"
            )
          }

          override fun deliveryComplete(token: IMqttDeliveryToken?) {
          }
        })

        val options = MqttConnectOptions().apply {
          isCleanSession = cleanSession
          isAutomaticReconnect = autoReconnect
          keepAliveInterval = keepAlive
          this.connectionTimeout = connectionTimeout
          if (!username.isNullOrEmpty()) {
            userName = username
          }
          if (!password.isNullOrEmpty()) {
            this.password = password.toCharArray()
          }
        }

        client.connect(options)
        mqttClient = client
      } catch (e: Exception) {
        pushEvent("error", message = e.message ?: "连接失败")
        console.log("[uni-mqtt-tcp] connect error", e.message ?: "unknown")
      }
    }
  }

  fun publish(topic: String, payload: String, qos: Int, retained: Boolean): Boolean {
    val client = mqttClient
    if (client == null || !client.isConnected) {
      pushEvent("error", topic = topic, message = "MQTT 未连接")
      return false
    }

    worker.execute {
      try {
        val message = MqttMessage(payload.toByteArray(StandardCharsets.UTF_8)).apply {
          this.qos = qos
          isRetained = retained
        }
        client.publish(topic, message)
        pushEvent("published", topic = topic, payload = payload, message = "发布成功")
      } catch (e: Exception) {
        pushEvent("error", topic = topic, message = e.message ?: "发布失败")
      }
    }
    return true
  }

  fun disconnect() {
    worker.execute {
      closeClientQuietly()
      pushEvent("closed", message = "连接已关闭")
    }
  }

  fun isConnected(): Boolean {
    return mqttClient?.isConnected == true
  }

  fun pollEvent(): String? {
    return eventQueue.poll()
  }

  private fun closeClientQuietly() {
    try {
      mqttClient?.let { client ->
        if (client.isConnected) {
          client.disconnect()
        }
        client.close(true)
      }
    } catch (_: Exception) {
    } finally {
      mqttClient = null
    }
  }

  private fun pushEvent(type: String, topic: String = "", payload: String = "", message: String = "") {
    eventQueue.offer(
      "{" +
        "\"type\":\"${escape(type)}\"," +
        "\"topic\":\"${escape(topic)}\"," +
        "\"payload\":\"${escape(payload)}\"," +
        "\"message\":\"${escape(message)}\"" +
      "}"
    )
  }

  private fun escape(value: String): String {
    return value
      .replace("\\", "\\\\")
      .replace("\"", "\\\"")
      .replace("\r", "\\r")
      .replace("\n", "\\n")
  }
}
