<template>
	<view class="page">
		<view class="status-bar-spacer"></view>
		<view class="hero-card">
			<view class="hero-top">
				<view>
					<view class="title">智能环境监测</view>
					<view class="subtitle">Air780E -> 基站 -> 手机 App</view>
				</view>
				<view class="hero-actions">
					<view class="status-pill" :class="statusClass">{{ statusText }}</view>
					<view class="config-btn pressable" hover-class="pressable-hover" @click="connect">连接设备</view>
				</view>
			</view>

			<view class="topic-box summary-box">
				<view class="summary-item">
					<view class="summary-label">采样点数</view>
					<view class="summary-value">{{ historyCount }}</view>
				</view>
				<view class="summary-item">
					<view class="summary-label">最近更新</view>
					<view class="summary-value">{{ lastUpdateText }}</view>
				</view>
				<view class="summary-item">
					<view class="summary-label">设备状态</view>
					<view class="summary-value">{{ deviceStatusText }}</view>
				</view>
			</view>
		</view>

		<view v-if="hasCriticalAlert" class="alert-banner">
			<view class="alert-dot"></view>
			<view class="alert-text">{{ criticalAlertText }}</view>
		</view>

		<view class="sensor-list">
			<view class="sensor-card pressable-card" hover-class="pressable-card-hover" :class="[temperatureLevel.className, temperatureLevel.flashClass]" :style="temperatureCardStyle">
				<view class="sensor-main">
					<view class="sensor-icon sensor-icon-temperature">🌡️</view>
					<view class="sensor-center">
						<view class="sensor-short-label">温</view>
						<view class="sensor-value">{{ displayValueWithUnit(sensorData.temperature, '°C') }}</view>
						<view class="sensor-label">当前温度</view>
					</view>
					<view class="sensor-side">
					<view class="sensor-side-title">舒适参考</view>
						<view class="sensor-side-value">18-24°C</view>
						<view class="sensor-side-desc">{{ temperatureHint }}</view>
					</view>
				</view>
				<view class="danger-badge" :class="temperatureLevel.className">{{ temperatureLevel.text }}</view>
			</view>

			<view class="sensor-card pressable-card" hover-class="pressable-card-hover" :class="[humidityLevel.className, humidityLevel.flashClass]" :style="humidityCardStyle">
				<view class="sensor-main">
					<view class="sensor-icon sensor-icon-humidity">💧</view>
					<view class="sensor-center">
						<view class="sensor-short-label">湿</view>
						<view class="sensor-value">{{ displayValueWithUnit(sensorData.humidity, '%RH') }}</view>
						<view class="sensor-label">环境湿度</view>
					</view>
					<view class="sensor-side">
						<view class="sensor-side-title">适宜范围</view>
						<view class="sensor-side-value">30-70%RH</view>
						<view class="sensor-side-desc">{{ humidityHint }}</view>
					</view>
				</view>
				<view class="danger-badge" :class="humidityLevel.className">{{ humidityLevel.text }}</view>
			</view>

			<view class="sensor-card pressable-card" hover-class="pressable-card-hover" :class="[lightLevel.className, lightLevel.flashClass]" :style="lightCardStyle">
				<view class="sensor-main">
					<view class="sensor-icon sensor-icon-light">☀️</view>
					<view class="sensor-center">
						<view class="sensor-short-label">光</view>
						<view class="sensor-value">{{ displayValueWithUnit(sensorData.lightIntensity, 'lx') }}</view>
						<view class="sensor-label">光照强度</view>
					</view>
					<view class="sensor-side">
						<view class="sensor-side-title">建议区间</view>
						<view class="sensor-side-value">100-1000lx</view>
						<view class="sensor-side-desc">{{ lightHint }}</view>
					</view>
				</view>
				<view class="danger-badge" :class="lightLevel.className">{{ lightLevel.text }}</view>
			</view>

			<view class="sensor-card pressable-card" hover-class="pressable-card-hover" :class="[airQualityLevel.className, airQualityLevel.flashClass]" :style="airQualityCardStyle">
				<view class="sensor-main">
					<view class="sensor-icon sensor-icon-air">🌫️</view>
					<view class="sensor-center">
						<view class="sensor-short-label">污</view>
						<view class="sensor-value">{{ displayValueWithUnit(sensorData.airQuality, '%') }}</view>
						<view class="sensor-label">空气污染程度</view>
					</view>
					<view class="sensor-side">
						<view class="sensor-side-title">当前状态</view>
						<view class="sensor-side-value">{{ airQualityLevel.text }}</view>
						<view class="sensor-side-desc">{{ airQualityHint }}</view>
					</view>
				</view>
				<view class="danger-badge" :class="airQualityLevel.className">{{ airQualityLevel.text }}</view>
			</view>

			<view class="sensor-card pressable-card" hover-class="pressable-card-hover" :class="[coLevelClass, coLevelFlashClass]" :style="coCardStyle">
				<view class="sensor-main">
					<view class="sensor-icon sensor-icon-co">⚠️</view>
					<view class="sensor-center">
						<view class="sensor-short-label">CO</view>
						<view class="sensor-value">{{ displayValueWithUnit(sensorData.carbonMonoxide, 'ppm') }}</view>
						<view class="sensor-label">一氧化碳浓度</view>
					</view>
					<view class="sensor-side">
						<view class="sensor-side-title">安全阈值</view>
						<view class="sensor-side-value">低于 30ppm</view>
						<view class="sensor-side-desc">{{ coHint }}</view>
					</view>
				</view>
				<view class="danger-badge" :class="coLevelClass">{{ coLevelText }}</view>
			</view>
		</view>

		<view class="history-panel collapsible-panel">
			<view class="history-header pressable" hover-class="pressable-hover" @click="toggleHistoryPanel">
				<view class="history-title">历史记录</view>
				<view class="history-header-right">
					<view class="history-subtitle">默认显示最近{{ historyLimit }}个采样点，左滑可查看更早历史</view>
					<view class="collapse-arrow">{{ historyExpanded ? '收起' : '展开' }}</view>
				</view>
			</view>
			<view v-if="historyExpanded" class="history-tabs">
				<view
					v-for="item in historyOptions"
					:key="item.key"
					class="history-tab pressable"
					hover-class="pressable-hover"
					:class="{ 'history-tab-active': currentHistoryKey === item.key }"
					@click="selectHistoryKey(item.key)"
				>
					{{ item.label }}
				</view>
			</view>
			<scroll-view v-if="historyExpanded" class="history-scroll" scroll-x :scroll-left="historyScrollLeft" show-scrollbar="false">
				<canvas
					canvas-id="historyCanvas"
					id="historyCanvas"
					class="history-canvas"
					:style="{ width: chartCanvasWidth + 'px', height: chartHeight + 'px' }"
				></canvas>
			</scroll-view>
		</view>

		<view class="log-panel collapsible-panel">
			<view class="log-header pressable" hover-class="pressable-hover" @click="toggleReceivedPanel">
				<view class="log-title">数据接收</view>
				<view class="history-header-right">
					<view class="history-subtitle">显示接收到的数据与时间戳</view>
					<view class="collapse-arrow">{{ receivedExpanded ? '收起' : '展开' }}</view>
				</view>
			</view>
			<view v-if="receivedExpanded" class="log-toolbar">
				<view class="mini-tool-btn ghost-btn pressable" hover-class="pressable-hover" @click.stop="clearReceivedRecords">清空记录</view>
			</view>
			<scroll-view v-if="receivedExpanded" scroll-y class="log-scroll">
				<view v-if="receivedRecords.length === 0" class="log-empty">暂无接收数据，收到下行消息后会在这里按时间记录</view>
				<view v-for="(item, index) in receivedRecords" :key="index" class="log-item">
					<text class="log-time">{{ item.time }}</text>
					<text class="log-type">{{ item.type }}</text>
					<text class="log-message">{{ item.message }}</text>
				</view>
			</scroll-view>
		</view>

		<view v-if="showConfigPopup" class="popup-mask" @click="closeConfigPopup">
			<view class="popup-card" @click.stop>
				<view class="popup-title">MQTT 连接配置</view>
				<input v-model="form.host" class="field-input" type="text" placeholder="服务器地址，可填 tcp://host:port" />
				<input v-model="form.port" class="field-input" type="number" placeholder="端口" />
				<input v-model="form.username" class="field-input" type="text" placeholder="用户名" />
				<input v-model="form.password" class="field-input" password placeholder="密码" />
				<input v-model="form.publishTopic" class="field-input" type="text" placeholder="发布主题" />
				<input v-model="form.subscribeTopic" class="field-input" type="text" placeholder="订阅主题" />
				<input v-model="form.clientId" class="field-input" type="text" placeholder="客户端 ID，可选" />

				<view class="popup-actions">
					<button hover-class="button-hover" @click="closeConfigPopup">取消</button>
					<button type="primary" hover-class="button-hover" @click="saveAndConnect">保存并连接</button>
				</view>
			</view>
		</view>

	</view>
</template>

<script>
	import mqttService from '@/utils/mqtt/service.js'
	import { parseSensorLine } from '@/utils/mqtt/sensor-parser.js'

	const STORAGE_KEY = 'mqtt_tcp_config'

	export default {
		data() {
			return {
				showConfigPopup: false,
				historyExpanded: false,
				receivedExpanded: false,
				pageActive: true,
				logs: [],
				receivedRecords: [],
				statusText: '未连接',
				statusClass: 'status-idle',
				connectionState: 'disconnected',
				publishTopic: '{YOUR_DEVICE_ID}/up',
				subscribeTopic: '{YOUR_DEVICE_ID}/down',
				lastPublish: '暂无',
				lastUpdateText: '--',
				publishIntervalSeconds: 10,
				historyLimit: 24,
				currentHistoryKey: 'temperature',
				chartWidth: 300,
				chartCanvasWidth: 860,
				chartHeight: 220,
				historyScrollLeft: 0,
				historyOptions: [
					{ key: 'temperature', label: '温度' },
					{ key: 'humidity', label: '湿度' },
					{ key: 'lightIntensity', label: '光照' },
					{ key: 'airQuality', label: '污染度' },
					{ key: 'carbonMonoxide', label: 'CO' }
				],
				historyRecords: {
					temperature: [],
					humidity: [],
					lightIntensity: [],
					airQuality: [],
					carbonMonoxide: []
				},
				form: {
					host: 'lbsmqtt.airm2m.com',
					port: '1884',
					username: 'user',
					password: 'password',
					publishTopic: '{YOUR_DEVICE_ID}/up',
					subscribeTopic: '{YOUR_DEVICE_ID}/down',
					clientId: ''
				},
				sensorData: {
					temperature: null,
					humidity: null,
					lightIntensity: null,
					airQuality: null,
					carbonMonoxide: null
				}
			}
		},
		onReady() {
			this.pageActive = true
			try {
				const info = uni.getSystemInfoSync()
				this.chartWidth = Math.floor(info.windowWidth * 0.82)
				this.chartCanvasWidth = this.getHistoryCanvasWidth()
			} catch (_) {
				this.chartWidth = 300
				this.chartCanvasWidth = this.getHistoryCanvasWidth()
			}
			this.scrollHistoryToLatest()
			this.renderHistoryChart()
		},
		onLoad() {
			this.pageActive = true
			this.loadSavedConfig()
			this.addLog('init', '页面加载，开始初始化 MQTT 配置')
			const initOk = this.applyConfig()
			if (!initOk) {
				const pluginStatus = mqttService.getPluginStatus()
				this.statusText = '插件不可用'
				this.statusClass = 'status-offline'
				this.connectionState = 'error'
				this.addLog('error', pluginStatus.message || '当前运行环境未加载 uni-mqtt-tcp')
				uni.showModal({
					title: 'MQTT 插件不可用',
					content: pluginStatus.message || '当前运行环境未加载 uni-mqtt-tcp，请使用自定义基座或云打包。',
					showCancel: false
				})
			}
			mqttService.onEvent((event) => {
				this.addLog(event.type || 'event', this.formatEventMessage(event))
				const statusMap = {
					connecting: '连接中',
					connected: '已连接',
					reconnected: '已重连',
					subscribed: '已订阅',
					published: '发布成功',
					message: '收到下行消息',
					disconnected: '连接断开',
					closed: '已关闭',
					error: '发生错误'
				}

				if (event.type === 'connecting' || event.type === 'connected' || event.type === 'reconnected' || event.type === 'subscribed' || event.type === 'disconnected' || event.type === 'closed' || event.type === 'error') {
					this.connectionState = event.type
					this.statusText = statusMap[event.type] || event.type
					this.statusClass = this.getStatusClass(event.type)
				}

				if (event.type === 'published' && event.payload) {
					this.lastPublish = event.payload
				}

				if (event.type === 'message' && event.payload) {
					this.applyIncomingMessage(event.payload)
				}

				if (event.type === 'error' && event.message) {
					uni.showToast({
						title: event.message,
						icon: 'none'
					})
				}
			})
			this.syncConnectionState()
		},
		onShow() {
			this.pageActive = true
			this.syncConnectionState()
		},
		onUnload() {
			this.pageActive = false
			mqttService.disconnect()
		},
		computed: {
			deviceStatusText() {
				if (this.connectionState === 'connecting') {
					return '连接中'
				}
				if (this.connectionState === 'connected' || this.connectionState === 'reconnected' || this.connectionState === 'subscribed') {
					return '已连接'
				}
				return '未连接'
			},
			historyCount() {
				return this.historyRecords.temperature.length
			},
			hasCriticalAlert() {
				return this.temperatureLevel.flashClass === 'flash-card' ||
					this.humidityLevel.flashClass === 'flash-card' ||
					this.lightLevel.flashClass === 'flash-card' ||
					this.airQualityLevel.flashClass === 'flash-card' ||
					this.coLevelFlashClass === 'flash-card'
			},
			criticalAlertText() {
				const alerts = []
				if (this.temperatureLevel.flashClass === 'flash-card') {
					alerts.push(`温度过高 ${this.sensorData.temperature}°C`)
				}
				if (this.humidityLevel.flashClass === 'flash-card') {
					alerts.push(`湿度异常 ${this.sensorData.humidity}%RH`)
				}
				if (this.lightLevel.flashClass === 'flash-card') {
					alerts.push(`光照过强 ${this.sensorData.lightIntensity}lx`)
				}
				if (this.airQualityLevel.flashClass === 'flash-card') {
					alerts.push(`污染偏高 ${this.sensorData.airQuality}%`)
				}
				if (this.coLevelFlashClass === 'flash-card') {
					alerts.push(`CO 危险 ${this.sensorData.carbonMonoxide}ppm`)
				}
				return alerts.join(' · ')
			},
			coLevelText() {
				if (!this.hasValue(this.sensorData.carbonMonoxide)) {
					return '待更新'
				}
				const value = Number(this.sensorData.carbonMonoxide || 0)
				if (value >= 60) {
					return '危险'
				}
				if (value >= 30) {
					return '警告'
				}
				return '正常'
			},
			coLevelClass() {
				if (!this.hasValue(this.sensorData.carbonMonoxide)) {
					return 'danger-idle'
				}
				const value = Number(this.sensorData.carbonMonoxide || 0)
				if (value >= 60) {
					return 'danger-high'
				}
				if (value >= 30) {
					return 'danger-mid'
				}
				return 'danger-safe'
			},
			coLevelFlashClass() {
				if (!this.hasValue(this.sensorData.carbonMonoxide)) {
					return ''
				}
				const value = Number(this.sensorData.carbonMonoxide || 0)
				return value >= 60 ? 'flash-card' : ''
			},
			temperatureLevel() {
				if (!this.hasValue(this.sensorData.temperature)) {
					return { text: '待更新', className: 'danger-idle', flashClass: '' }
				}
				const value = Number(this.sensorData.temperature || 0)
				if (value < 18) {
					return { text: '偏低', className: 'danger-mid', flashClass: '' }
				}
				if (value <= 24) {
					return { text: '正常', className: 'danger-safe', flashClass: '' }
				}
				if (value <= 30) {
					return { text: '偏高', className: 'danger-mid', flashClass: '' }
				}
				return { text: '高温', className: 'danger-high', flashClass: 'flash-card' }
			},
			humidityLevel() {
				if (!this.hasValue(this.sensorData.humidity)) {
					return { text: '待更新', className: 'danger-idle', flashClass: '' }
				}
				const value = Number(this.sensorData.humidity || 0)
				if (value < 30) {
					return { text: '干燥', className: 'danger-mid', flashClass: '' }
				}
				if (value <= 70) {
					return { text: '适宜', className: 'danger-safe', flashClass: '' }
				}
				if (value <= 85) {
					return { text: '潮湿', className: 'danger-mid', flashClass: '' }
				}
				return { text: '过湿', className: 'danger-high', flashClass: 'flash-card' }
			},
			lightLevel() {
				if (!this.hasValue(this.sensorData.lightIntensity)) {
					return { text: '待更新', className: 'danger-idle', flashClass: '' }
				}
				const value = Number(this.sensorData.lightIntensity || 0)
				if (value < 100) {
					return { text: '过暗', className: 'danger-mid', flashClass: '' }
				}
				if (value <= 1000) {
					return { text: '正常', className: 'danger-safe', flashClass: '' }
				}
				if (value <= 2000) {
					return { text: '偏强', className: 'danger-mid', flashClass: '' }
				}
				return { text: '刺眼', className: 'danger-high', flashClass: 'flash-card' }
			},
			airQualityLevel() {
				if (!this.hasValue(this.sensorData.airQuality)) {
					return { text: '待更新', className: 'danger-idle', flashClass: '' }
				}
				const value = Number(this.sensorData.airQuality || 0)
				if (value <= 10) {
					return { text: '优', className: 'danger-safe', flashClass: '' }
				}
				if (value <= 20) {
					return { text: '良', className: 'danger-safe', flashClass: '' }
				}
				if (value <= 30) {
					return { text: '轻微污染', className: 'danger-mid', flashClass: '' }
				}
				if (value <= 60) {
					return { text: '中度污染', className: 'danger-mid', flashClass: '' }
				}
				return { text: '重度污染', className: 'danger-high', flashClass: 'flash-card' }
			},
			temperatureCardStyle() {
				return this.buildTemperatureCardStyle(this.sensorData.temperature)
			},
			humidityCardStyle() {
				return this.buildHumidityCardStyle(this.sensorData.humidity)
			},
			lightCardStyle() {
				return this.buildLightCardStyle(this.sensorData.lightIntensity)
			},
			airQualityCardStyle() {
				return this.buildAirQualityCardStyle(this.sensorData.airQuality)
			},
			coCardStyle() {
				return this.buildCoCardStyle(this.sensorData.carbonMonoxide)
			},
			temperatureHint() {
				if (!this.hasValue(this.sensorData.temperature)) {
					return '等待温度采样数据'
				}
				const value = Number(this.sensorData.temperature)
				if (value < 18) {
					return '环境偏冷，建议适当升温'
				}
				if (value <= 24) {
					return '环境处于舒适区'
				}
				return '环境偏暖，建议通风降温'
			},
			humidityHint() {
				if (!this.hasValue(this.sensorData.humidity)) {
					return '等待湿度采样数据'
				}
				const value = Number(this.sensorData.humidity)
				if (value < 30) {
					return '环境偏干，建议适当补水'
				}
				if (value <= 70) {
					return '湿度状态平稳'
				}
				return '环境偏湿，建议加强通风'
			},
			lightHint() {
				if (!this.hasValue(this.sensorData.lightIntensity)) {
					return '等待光照采样数据'
				}
				const value = Number(this.sensorData.lightIntensity)
				if (value < 100) {
					return '环境偏暗，建议补充照明'
				}
				if (value <= 1000) {
					return '采光条件良好'
				}
				return '光照偏强，建议适当遮光'
			},
			airQualityHint() {
				if (!this.hasValue(this.sensorData.airQuality)) {
					return '等待污染采样数据'
				}
				return this.airQualityLevel.text === '优' || this.airQualityLevel.text === '良'
					? '空气状态良好'
					: '建议及时净化空气'
			},
			coHint() {
				if (!this.hasValue(this.sensorData.carbonMonoxide)) {
					return '等待 CO 采样数据'
				}
				return this.coLevelText === '正常' ? '当前未见明显风险' : '请立即检查燃气环境'
			}
		},
		methods: {
			toggleHistoryPanel() {
				this.historyExpanded = !this.historyExpanded
				if (this.historyExpanded) {
					this.$nextTick(() => {
						if (!this.pageActive) {
							return
						}
						this.renderHistoryChart()
						this.scrollHistoryToLatest(true)
					})
				}
			},
			toggleReceivedPanel() {
				this.receivedExpanded = !this.receivedExpanded
			},
			addLog(type, message) {
				const now = new Date()
				const pad = (value) => String(value).padStart(2, '0')
				const time = `${pad(now.getHours())}:${pad(now.getMinutes())}:${pad(now.getSeconds())}`
				this.logs.unshift({ time, type, message })
				if (this.logs.length > 30) {
					this.logs = this.logs.slice(0, 30)
				}
			},
			clearLogs() {
				this.logs = []
			},
			clearReceivedRecords() {
				this.receivedRecords = []
			},
			addReceivedRecord(type, message) {
				const now = new Date()
				const pad = (value) => String(value).padStart(2, '0')
				const time = `${pad(now.getHours())}:${pad(now.getMinutes())}:${pad(now.getSeconds())}`
				this.receivedRecords.unshift({ time, type, message })
				if (this.receivedRecords.length > 50) {
					this.receivedRecords = this.receivedRecords.slice(0, 50)
				}
			},
			formatSensorSummary(data) {
				return `温度 ${this.displayValue(data.temperature)}℃，湿度 ${this.displayValue(data.humidity)}%RH，光照 ${this.displayValue(data.lightIntensity)}lx，污染 ${this.displayValue(data.airQuality)}%，CO ${this.displayValue(data.carbonMonoxide)}ppm`
			},
			readMessageNumber(source, keys, fallbackValue) {
				for (let i = 0; i < keys.length; i += 1) {
					const key = keys[i]
					if (source[key] !== undefined && source[key] !== null && source[key] !== '') {
						const parsed = Number(source[key])
						return Number.isNaN(parsed) ? fallbackValue : parsed
					}
				}
				return fallbackValue
			},
			syncConnectionState() {
				try {
					if (mqttService.isConnected()) {
						this.connectionState = 'connected'
						this.statusText = '已连接'
						this.statusClass = 'status-online'
					} else if (this.connectionState !== 'connecting') {
						this.connectionState = 'disconnected'
						this.statusText = '未连接'
						this.statusClass = 'status-idle'
					}
				} catch (_) {
					if (this.connectionState !== 'connecting') {
						this.connectionState = 'disconnected'
						this.statusText = '未连接'
						this.statusClass = 'status-idle'
					}
				}
			},
			hasValue(value) {
				return !(value === null || value === undefined || value === '')
			},
			displayValue(value) {
				return this.hasValue(value) ? String(value) : '--'
			},
			displayValueWithUnit(value, unit) {
				return this.hasValue(value) ? `${value}${unit}` : `-- ${unit}`
			},
			formatEventMessage(event) {
				const parts = []
				if (event.type) {
					parts.push(`type=${event.type}`)
				}
				if (event.message) {
					parts.push(event.message)
				}
				if (event.topic) {
					parts.push(`topic=${event.topic}`)
				}
				if (event.payload) {
					parts.push(`payload=${event.payload}`)
				}
				return parts.join(' | ') || '收到事件但无详细内容'
			},
			selectHistoryKey(key) {
				this.currentHistoryKey = key
				this.chartCanvasWidth = this.getHistoryCanvasWidth()
				this.renderHistoryChart()
				this.scrollHistoryToLatest(true)
			},
			appendHistoryRecord(nextData) {
				this.lastUpdateText = this.getNowText()
				Object.keys(this.historyRecords).forEach((key) => {
					const value = nextData[key]
					if (this.hasValue(value)) {
						this.historyRecords[key] = [...this.historyRecords[key], Number(value)]
					}
				})
				this.chartCanvasWidth = this.getHistoryCanvasWidth()
				this.renderHistoryChart()
				this.scrollHistoryToLatest(true)
			},
			getHistoryCanvasWidth() {
				const list = this.historyRecords[this.currentHistoryKey] || []
				const pointCount = Math.max(list.length, 1)
				const rightSafeSpace = 18
				const horizontalPadding = 34 + 18 + rightSafeSpace
				const visibleChartWidth = this.chartWidth - horizontalPadding
				const pointSpacing = visibleChartWidth / Math.max(this.historyLimit - 1, 1)
				if (pointCount <= this.historyLimit) {
					return this.chartWidth
				}
				const baseWidth = horizontalPadding + pointSpacing * Math.max(pointCount - 1, 1)
				return Math.max(this.chartWidth, baseWidth)
			},
			scrollHistoryToLatest(forceReset) {
				if (!this.pageActive || !this.historyExpanded) {
					return
				}
				const maxScroll = Math.max(0, this.chartCanvasWidth - this.chartWidth)
				if (forceReset) {
					this.historyScrollLeft = 0
				}
				this.$nextTick(() => {
					if (!this.pageActive || !this.historyExpanded) {
						return
					}
					this.historyScrollLeft = maxScroll
					this.$nextTick(() => {
						if (!this.pageActive || !this.historyExpanded) {
							return
						}
						this.historyScrollLeft = maxScroll + 1
						this.$nextTick(() => {
							if (!this.pageActive || !this.historyExpanded) {
								return
							}
							this.historyScrollLeft = maxScroll
						})
					})
				})
			},
			getNowText() {
				const now = new Date()
				const pad = (value) => String(value).padStart(2, '0')
				return `${pad(now.getHours())}:${pad(now.getMinutes())}:${pad(now.getSeconds())}`
			},
			renderHistoryChart() {
				if (!this.pageActive || !this.historyExpanded) {
					return
				}
				this.$nextTick(() => {
					if (!this.pageActive || !this.historyExpanded) {
						return
					}
					const ctx = uni.createCanvasContext('historyCanvas', this)
					const width = this.chartCanvasWidth
					const height = this.chartHeight
					const padding = { top: 28, right: 26, bottom: 34, left: 34 }
					const list = this.historyRecords[this.currentHistoryKey] || []

					ctx.clearRect(0, 0, width, height)
					ctx.setFillStyle('rgba(255,255,255,0.02)')
					ctx.fillRect(0, 0, width, height)

					ctx.setStrokeStyle('rgba(255,255,255,0.08)')
					ctx.setLineWidth(1)
					for (let i = 0; i < 4; i += 1) {
						const y = padding.top + ((height - padding.top - padding.bottom) / 3) * i
						ctx.beginPath()
						ctx.moveTo(padding.left, y)
						ctx.lineTo(width - padding.right, y)
						ctx.stroke()
					}

					if (list.length === 0) {
						ctx.setFillStyle('rgba(238,248,255,0.72)')
						ctx.setFontSize(14)
						ctx.fillText('暂无历史数据，请先接收传感器消息', 36, height / 2)
						ctx.draw()
						return
					}

					const max = Math.max(...list)
					const min = Math.min(...list)
					const range = max === min ? 1 : max - min
					const chartWidth = width - padding.left - padding.right
					const chartHeight = height - padding.top - padding.bottom
					const visibleChartWidth = this.chartWidth - padding.left - padding.right
					const visiblePointCount = Math.max(this.historyLimit, 2)
					const stepX = visibleChartWidth / Math.max(visiblePointCount - 1, 1)

					ctx.setStrokeStyle('#63e8a1')
					ctx.setLineWidth(2)
					ctx.beginPath()

					list.forEach((value, index) => {
						const x = padding.left + stepX * index
						const y = padding.top + chartHeight - ((value - min) / range) * chartHeight
						if (index === 0) {
							ctx.moveTo(x, y)
						} else {
							ctx.lineTo(x, y)
						}
					})
					ctx.stroke()

					list.forEach((value, index) => {
						const x = padding.left + stepX * index
						const y = padding.top + chartHeight - ((value - min) / range) * chartHeight
						ctx.setFillStyle('#53a6ff')
						ctx.beginPath()
						ctx.arc(x, y, 2, 0, Math.PI * 2)
						ctx.fill()

						if (index === 0 || index === list.length - 1 || index % 4 === 0) {
							ctx.setFillStyle('rgba(238,248,255,0.64)')
							ctx.setFontSize(10)
							const pointLabel = `${index + 1}`
							ctx.fillText(pointLabel, x - 4, height - 10)
						}
					})

					ctx.setFillStyle('rgba(238,248,255,0.72)')
					ctx.setFontSize(12)
					ctx.fillText(String(max), 4, padding.top + 4)
					ctx.fillText(String(min), 4, height - padding.bottom)
					const latestX = padding.left + stepX * (list.length - 1)
					const recentTextX = latestX < padding.left + 120 ? width - padding.right - 80 : padding.left
					ctx.fillText(`最近 ${list.length} 次`, recentTextX, 18)
					const bubbleX = latestX < padding.left + 80 ? latestX + 6 : latestX - 10
					const bubbleSafeX = Math.min(Math.max(bubbleX, padding.left + 4), width - padding.right - 40)
					const bubbleY = latestX < padding.left + 80 ? padding.top + 2 : padding.top - 20
					const bubblePointsDown = latestX < padding.left + 80
					ctx.setFillStyle('rgba(142, 239, 197, 0.95)')
					this.drawLatestBubble(ctx, bubbleSafeX, bubbleY, 34, 18, 8, bubblePointsDown)
					ctx.setFillStyle('#0b3042')
					ctx.setFontSize(11)
					ctx.fillText('最新', bubbleSafeX + 7, bubbleY + 12)

					const latestY = padding.top + chartHeight - ((list[list.length - 1] - min) / range) * chartHeight
					ctx.setFillStyle('#7ff7c0')
					ctx.beginPath()
					ctx.arc(latestX, latestY, 3, 0, Math.PI * 2)
					ctx.fill()
					ctx.draw()
				})
			},
			buildCardStyle(value, min, max, startColor, endColor) {
				const safeValue = Number(value || 0)
				const ratio = this.clamp((safeValue - min) / (max - min), 0, 1)
				const strong = this.mixColor(startColor, endColor, ratio)
				const soft = this.mixColor(startColor, [255, 255, 255], 0.18)
				return {
					background: `linear-gradient(135deg, rgba(${strong[0]}, ${strong[1]}, ${strong[2]}, ${0.58 + ratio * 0.22}), rgba(${soft[0]}, ${soft[1]}, ${soft[2]}, 0.18))`,
					boxShadow: `0 18rpx 38rpx rgba(${strong[0]}, ${strong[1]}, ${strong[2]}, ${0.12 + ratio * 0.18})`
				}
			},
			buildTemperatureCardStyle(value) {
				if (!this.hasValue(value)) {
					return this.buildCardStyle(0, 0, 1, [125, 150, 170], [125, 150, 170])
				}

				const temp = Number(value)
				if (temp < 18) {
					return this.buildCardStyle(temp, 0, 18, [86, 168, 255], [72, 214, 255])
				}

				if (temp <= 24) {
					return this.buildCardStyle(temp, 18, 24, [72, 214, 255], [88, 232, 164])
				}

				return this.buildCardStyle(temp, 24, 40, [255, 184, 92], [255, 94, 94])
			},
			buildHumidityCardStyle(value) {
				if (!this.hasValue(value)) {
					return this.buildCardStyle(0, 0, 1, [125, 150, 170], [125, 150, 170])
				}

				const humidity = Number(value)
				if (humidity < 30) {
					return this.buildCardStyle(humidity, 0, 30, [206, 224, 239], [136, 188, 255])
				}

				if (humidity <= 70) {
					return this.buildCardStyle(humidity, 30, 70, [104, 219, 173], [78, 232, 196])
				}

				return this.buildCardStyle(humidity, 70, 100, [122, 203, 176], [255, 170, 82])
			},
			buildLightCardStyle(value) {
				if (!this.hasValue(value)) {
					return this.buildCardStyle(0, 0, 1, [125, 150, 170], [125, 150, 170])
				}

				const light = Number(value)
				if (light < 100) {
					return this.buildCardStyle(light, 0, 100, [107, 125, 168], [151, 173, 210])
				}

				if (light <= 1000) {
					return this.buildCardStyle(light, 100, 1000, [187, 206, 227], [255, 214, 97])
				}

				return this.buildCardStyle(light, 1000, 2500, [255, 205, 98], [255, 136, 70])
			},
			buildAirQualityCardStyle(value) {
				if (!this.hasValue(value)) {
					return this.buildCardStyle(0, 0, 1, [125, 150, 170], [125, 150, 170])
				}

				const air = Number(value)
				if (air <= 20) {
					return this.buildCardStyle(air, 0, 20, [98, 220, 156], [91, 236, 188])
				}

				if (air <= 30) {
					return this.buildCardStyle(air, 20, 30, [118, 225, 132], [255, 210, 94])
				}

				if (air <= 60) {
					return this.buildCardStyle(air, 30, 60, [255, 201, 87], [255, 148, 79])
				}

				return this.buildCardStyle(air, 60, 100, [255, 148, 79], [255, 84, 84])
			},
			buildCoCardStyle(value) {
				if (!this.hasValue(value)) {
					return this.buildCardStyle(0, 0, 1, [125, 150, 170], [125, 150, 170])
				}

				const co = Number(value)
				if (co < 30) {
					return this.buildCardStyle(co, 0, 30, [149, 162, 175], [93, 209, 157])
				}

				if (co < 60) {
					return this.buildCardStyle(co, 30, 60, [255, 196, 87], [255, 146, 74])
				}

				return this.buildCardStyle(co, 60, 120, [255, 132, 74], [255, 76, 76])
			},
			mixColor(start, end, ratio) {
				return start.map((item, index) => {
					return Math.round(item + (end[index] - item) * ratio)
				})
			},
			drawLatestBubble(ctx, x, y, width, height, radius, pointDown) {
				const r = Math.min(radius, width / 2, height / 2)
				const tailWidth = 8
				const tailHeight = 5
				ctx.beginPath()
				ctx.moveTo(x + r, y)
				ctx.lineTo(x + width - r, y)
				ctx.arc(x + width - r, y + r, r, -Math.PI / 2, 0)
				ctx.lineTo(x + width, y + height - r)
				ctx.arc(x + width - r, y + height - r, r, 0, Math.PI / 2)
				if (pointDown) {
					ctx.lineTo(x + width / 2 + tailWidth / 2, y + height)
					ctx.lineTo(x + width / 2, y + height + tailHeight)
					ctx.lineTo(x + width / 2 - tailWidth / 2, y + height)
				}
				ctx.lineTo(x + r, y + height)
				ctx.arc(x + r, y + height - r, r, Math.PI / 2, Math.PI)
				ctx.lineTo(x, y + r)
				ctx.arc(x + r, y + r, r, Math.PI, Math.PI * 1.5)
				ctx.closePath()
				ctx.fill()
			},
			clamp(value, min, max) {
				return Math.min(max, Math.max(min, value))
			},
			getStatusClass(type) {
				if (type === 'connected' || type === 'reconnected' || type === 'subscribed' || type === 'published') {
					return 'status-online'
				}
				if (type === 'connecting') {
					return 'status-pending'
				}
				if (type === 'error' || type === 'disconnected' || type === 'closed') {
					return 'status-offline'
				}
				return 'status-idle'
			},
			loadSavedConfig() {
				const saved = uni.getStorageSync(STORAGE_KEY)
				if (!saved) {
					return
				}

				this.form = {
					...this.form,
					...saved,
					port: String(saved.port || this.form.port)
				}
			},
			applyConfig() {
				const config = {
					host: (this.form.host || '').trim(),
					port: Number(this.form.port),
					username: this.form.username || '',
					password: this.form.password || '',
					publishTopic: this.form.publishTopic || '',
					subscribeTopic: this.form.subscribeTopic || '',
					clientId: (this.form.clientId || '').trim() || undefined
				}

				const initOk = mqttService.init(config)
				this.addLog('init', `初始化配置 host=${config.host}, port=${config.port}`)
				this.publishTopic = config.publishTopic
				this.subscribeTopic = config.subscribeTopic
				this.publishIntervalSeconds = 10
				return initOk
			},
			openConfigPopup() {
				this.showConfigPopup = true
			},
			closeConfigPopup() {
				this.showConfigPopup = false
			},
			validateForm() {
				if (!this.form.host || !String(this.form.host).trim()) {
					return '请输入服务器地址'
				}
				if (!this.form.port || Number(this.form.port) <= 0) {
					return '请输入正确端口'
				}
				if (!this.form.publishTopic || !String(this.form.publishTopic).trim()) {
					return '请输入发布主题'
				}
				if (!this.form.subscribeTopic || !String(this.form.subscribeTopic).trim()) {
					return '请输入订阅主题'
				}
				return ''
			},
			saveAndConnect() {
				const error = this.validateForm()
				if (error) {
					uni.showToast({
						title: error,
						icon: 'none'
					})
					return
				}

				const savedConfig = {
					host: String(this.form.host).trim(),
					port: Number(this.form.port),
					username: this.form.username || '',
					password: this.form.password || '',
					publishTopic: String(this.form.publishTopic).trim(),
					subscribeTopic: String(this.form.subscribeTopic).trim(),
					clientId: String(this.form.clientId || '').trim()
				}

				uni.setStorageSync(STORAGE_KEY, savedConfig)
				this.form.port = String(savedConfig.port)
				const initOk = this.applyConfig()
				if (!initOk) {
					const pluginStatus = mqttService.getPluginStatus()
					this.statusText = '插件不可用'
					this.statusClass = 'status-offline'
					this.connectionState = 'error'
					this.addLog('error', pluginStatus.message || '当前运行环境未加载 uni-mqtt-tcp')
					uni.showModal({
						title: '无法连接',
						content: pluginStatus.message || '当前运行环境未加载 uni-mqtt-tcp，请使用自定义基座或云打包。',
						showCancel: false
					})
					return
				}
				this.statusText = '连接中'
				this.statusClass = 'status-pending'
				this.connectionState = 'connecting'
				this.addLog('connect', `开始连接 host=${savedConfig.host}, port=${savedConfig.port}, username=${savedConfig.username || '空'}`)
				this.closeConfigPopup()

				uni.showToast({
					title: '正在连接 MQTT',
					icon: 'none'
				})

				let ok = false
				try {
					ok = mqttService.connect()
				} catch (connectError) {
					this.statusText = '连接失败'
					this.statusClass = 'status-offline'
					this.connectionState = 'error'
					this.addLog('error', (connectError && connectError.message) ? connectError.message : '请检查原生插件是否已生效')
					uni.showModal({
						title: '连接失败',
						content: (connectError && connectError.message) ? connectError.message : '请检查原生插件是否已生效',
						showCancel: false
					})
					return
				}

				if (!ok) {
					this.statusText = '初始化失败'
					this.statusClass = 'status-offline'
					this.connectionState = 'error'
					this.addLog('error', 'connectMqtt 返回 false，连接未发起')
					uni.showToast({
						title: '初始化失败',
						icon: 'none'
					})
					return
				}

				console.log('MQTT connect config:', mqttService.getConfig())
				this.addLog('connect', 'connectMqtt 已调用，等待原生事件返回')
			},
			connect() {
				this.addLog('ui', '打开连接配置弹窗')
				this.openConfigPopup()
			},
			disconnect() {
				mqttService.disconnect()
				this.statusText = '已断开'
				this.statusClass = 'status-offline'
				this.connectionState = 'disconnected'
				this.addLog('disconnect', '已手动断开 MQTT')
			},
			applyIncomingMessage(payload) {
				const text = String(payload || '').trim()
				if (!text) {
					return
				}

				let nextData = null

				try {
					const parsed = JSON.parse(text)
					if (parsed && typeof parsed === 'object') {
						nextData = {
							temperature: this.readMessageNumber(parsed, ['temperature'], this.sensorData.temperature),
							humidity: this.readMessageNumber(parsed, ['humidity'], this.sensorData.humidity),
							lightIntensity: this.readMessageNumber(parsed, ['lightIntensity', 'light'], this.sensorData.lightIntensity),
							airQuality: this.readMessageNumber(parsed, ['airQuality', 'airPollution'], this.sensorData.airQuality),
							carbonMonoxide: this.readMessageNumber(parsed, ['carbonMonoxide', 'co'], this.sensorData.carbonMonoxide)
						}
					}
				} catch (_) {
					nextData = parseSensorLine(text)
				}

				if (!nextData) {
					this.addLog('message', `下行消息未匹配数据格式: ${text}`)
					this.addReceivedRecord('原始数据', text)
					return
				}

				this.sensorData = nextData
				this.appendHistoryRecord(nextData)
				this.addReceivedRecord('解析数据', this.formatSensorSummary(nextData))
				this.addLog('message', '已根据下行消息刷新传感器数据')
			},
			publishOnce() {
				try {
					const payload = mqttService.publishSensorData(this.sensorData, {
						deviceId: 'YOUR_DEVICE_ID'
					})
					this.lastPublish = JSON.stringify(payload)
				} catch (error) {
					uni.showToast({
						title: error.message || '发布失败',
						icon: 'none'
					})
				}
			},
			startAutoPublish() {
				mqttService.startAutoPublish(() => this.sensorData, {
					deviceId: 'YOUR_DEVICE_ID'
				})
				uni.showToast({
					title: '已开始定时发布',
					icon: 'none'
				})
			},
			stopAutoPublish() {
				mqttService.stopAutoPublish()
				uni.showToast({
					title: '已停止定时发布',
					icon: 'none'
				})
			}
		}
	}
</script>

<style>
	.page {
		min-height: 100vh;
		padding: 18rpx 18rpx 22rpx;
		background:
			radial-gradient(circle at top right, rgba(82, 212, 167, 0.28), transparent 32%),
			radial-gradient(circle at top left, rgba(67, 165, 245, 0.24), transparent 28%),
			linear-gradient(180deg, #08263a 0%, #0a3142 38%, #0b1d2d 100%);
	}

	.status-bar-spacer {
		height: var(--status-bar-height);
	}

	.alert-banner {
		display: flex;
		align-items: center;
		margin-top: 12rpx;
		margin-bottom: 14rpx;
		padding: 14rpx 18rpx;
		border-radius: 22rpx;
		background: linear-gradient(135deg, rgba(255, 92, 92, 0.95), rgba(255, 145, 69, 0.9));
		box-shadow: 0 16rpx 30rpx rgba(255, 92, 92, 0.24);
		animation: banner-breathe 1.6s ease-in-out infinite;
	}

	.alert-dot {
		width: 18rpx;
		height: 18rpx;
		margin-right: 16rpx;
		border-radius: 50%;
		background: #fff8f0;
		box-shadow: 0 0 16rpx rgba(255, 255, 255, 0.72);
	}

	.alert-text {
		flex: 1;
		font-size: 22rpx;
		font-weight: 700;
		line-height: 1.5;
		color: #ffffff;
	}

	@keyframes banner-breathe {
		0% {
			transform: scale(1);
			box-shadow: 0 16rpx 30rpx rgba(255, 92, 92, 0.22);
		}
		50% {
			transform: scale(1.01);
			box-shadow: 0 20rpx 42rpx rgba(255, 92, 92, 0.34);
		}
		100% {
			transform: scale(1);
			box-shadow: 0 16rpx 30rpx rgba(255, 92, 92, 0.22);
		}
	}

	.hero-card {
		padding: 20rpx;
		border-radius: 24rpx;
		background: rgba(255, 255, 255, 0.08);
		backdrop-filter: blur(8px);
		box-shadow: 0 18rpx 42rpx rgba(4, 16, 24, 0.18);
		border: 2rpx solid rgba(255, 255, 255, 0.08);
	}

	.hero-top {
		display: flex;
		align-items: flex-start;
		justify-content: space-between;
	}

	.hero-actions {
		display: flex;
		flex-direction: column;
		align-items: flex-end;
		gap: 10rpx;
	}

	.title {
		font-size: 40rpx;
		font-weight: 700;
		color: #eff8ff;
		letter-spacing: 2rpx;
	}

	.subtitle {
		margin-top: 4rpx;
		font-size: 21rpx;
		color: rgba(233, 245, 255, 0.72);
	}

	.status-pill,
	.config-btn {
		min-width: 148rpx;
		padding: 10rpx 18rpx;
		border-radius: 999rpx;
		text-align: center;
		font-size: 22rpx;
		font-weight: 600;
		color: #ffffff;
	}

	.status-idle {
		background: rgba(139, 157, 173, 0.36);
	}

	.status-online {
		background: linear-gradient(135deg, #37b6ff, #56e9a8);
	}

	.status-pending {
		background: linear-gradient(135deg, #ffb84d, #ffd86a);
	}

	.status-offline {
		background: linear-gradient(135deg, #ff6b6b, #ff8e67);
	}

	.config-btn {
		background: linear-gradient(135deg, #53a6ff, #63e8a1);
		box-shadow: 0 10rpx 24rpx rgba(83, 166, 255, 0.3);
	}

	.topic-box {
		margin-top: 14rpx;
		padding: 14rpx 16rpx;
		border-radius: 18rpx;
		background: rgba(255, 255, 255, 0.06);
	}

	.summary-box {
		display: flex;
		justify-content: space-between;
		gap: 12rpx;
	}

	.summary-item {
		flex: 1;
		padding: 12rpx;
		border-radius: 16rpx;
		background: rgba(255, 255, 255, 0.06);
	}

	.summary-label {
		font-size: 20rpx;
		color: rgba(222, 240, 255, 0.72);
	}

	.summary-value {
		margin-top: 8rpx;
		font-size: 24rpx;
		font-weight: 700;
		color: #eef9ff;
	}

	.topic-label {
		font-size: 20rpx;
		color: rgba(222, 240, 255, 0.72);
	}

	.topic-value {
		margin: 4rpx 0 8rpx;
		font-size: 21rpx;
		color: #eef9ff;
		word-break: break-all;
	}

	.serial-box {
		padding: 12rpx;
		border-radius: 14rpx;
		background: rgba(255, 255, 255, 0.08);
		line-height: 1.45;
	}

	.mini-tools {
		display: flex;
		gap: 14rpx;
		margin-bottom: 10rpx;
	}

	.mini-tool-btn {
		padding: 9rpx 16rpx;
		border-radius: 999rpx;
		font-size: 21rpx;
		font-weight: 600;
		color: #ffffff;
		background: linear-gradient(135deg, rgba(74, 173, 255, 0.95), rgba(88, 232, 164, 0.9));
	}

	.ghost-btn {
		background: rgba(255, 255, 255, 0.12);
		color: #eef8ff;
	}

	.sensor-list {
		margin-top: 14rpx;
		display: flex;
		flex-direction: column;
		gap: 10rpx;
	}

	.history-panel {
		width: 90%;
		margin: 14rpx auto 0;
		padding: 18rpx;
		border-radius: 22rpx;
		background: rgba(255, 255, 255, 0.08);
		border: 2rpx solid rgba(255, 255, 255, 0.08);
		box-shadow: 0 14rpx 30rpx rgba(4, 16, 24, 0.18);
	}

	.history-header {
		display: flex;
		justify-content: space-between;
		align-items: center;
		gap: 12rpx;
	}

	.history-header-right {
		display: flex;
		align-items: center;
		gap: 14rpx;
	}

	.history-title {
		font-size: 28rpx;
		font-weight: 700;
		color: #eef8ff;
	}

	.history-subtitle {
		font-size: 20rpx;
		color: rgba(238, 248, 255, 0.72);
	}

	.collapse-arrow {
		padding: 8rpx 18rpx;
		border-radius: 999rpx;
		font-size: 20rpx;
		font-weight: 700;
		color: #eef8ff;
		background: rgba(255, 255, 255, 0.08);
	}

	.history-tabs {
		display: flex;
		flex-wrap: wrap;
		gap: 12rpx;
		margin-top: 16rpx;
	}

	.history-tab {
		padding: 10rpx 18rpx;
		border-radius: 999rpx;
		font-size: 21rpx;
		color: #eef8ff;
		background: rgba(255, 255, 255, 0.08);
	}

	.history-tab-active {
		background: linear-gradient(135deg, rgba(74, 173, 255, 0.95), rgba(88, 232, 164, 0.9));
		color: #ffffff;
	}

	.history-canvas {
		height: 220px;
		margin-top: 16rpx;
		border-radius: 18rpx;
		background: rgba(255, 255, 255, 0.04);
	}

	.history-scroll {
		width: 100%;
		white-space: nowrap;
	}

	.log-panel {
		width: 90%;
		margin: 14rpx auto 0;
		padding: 18rpx;
		border-radius: 22rpx;
		background: rgba(255, 255, 255, 0.08);
		border: 2rpx solid rgba(255, 255, 255, 0.08);
		box-shadow: 0 14rpx 30rpx rgba(4, 16, 24, 0.18);
	}

	.log-header {
		display: flex;
		align-items: center;
		justify-content: space-between;
		gap: 12rpx;
	}

	.log-title {
		font-size: 28rpx;
		font-weight: 700;
		color: #eef8ff;
	}

	.log-scroll {
		height: 620rpx;
		margin-top: 14rpx;
	}

	.log-toolbar {
		margin-top: 14rpx;
	}

	.log-empty {
		font-size: 21rpx;
		line-height: 1.6;
		color: rgba(238, 248, 255, 0.72);
	}

	.log-item {
		padding: 14rpx 0;
		border-bottom: 1rpx solid rgba(255, 255, 255, 0.08);
	}

	.log-time,
	.log-type,
	.log-message {
		display: block;
	}

	.log-time {
		font-size: 18rpx;
		color: rgba(238, 248, 255, 0.52);
	}

	.log-type {
		margin-top: 4rpx;
		font-size: 20rpx;
		font-weight: 700;
		color: #7ee4bc;
	}

	.log-message {
		margin-top: 6rpx;
		font-size: 22rpx;
		line-height: 1.5;
		color: #eef8ff;
		word-break: break-all;
		white-space: normal;
	}

	.sensor-card {
		position: relative;
		width: 90%;
		margin: 0 auto;
		min-height: 128rpx;
		padding: 16rpx;
		border-radius: 22rpx;
		border: 2rpx solid rgba(255, 255, 255, 0.18);
		box-shadow: inset 0 0 0 2rpx rgba(255, 255, 255, 0.04);
		transition: transform 0.35s ease, box-shadow 0.35s ease, background 0.35s ease;
	}

	.sensor-main {
		display: flex;
		align-items: center;
		justify-content: space-between;
		gap: 14rpx;
	}

	.sensor-card::after {
		content: '';
		position: absolute;
		top: 12rpx;
		right: 12rpx;
		width: 12rpx;
		height: 12rpx;
		border-radius: 50%;
		background: rgba(255, 255, 255, 0.42);
		box-shadow: 0 0 0 4rpx rgba(255, 255, 255, 0.08);
	}

	.sensor-icon {
		width: 52rpx;
		height: 52rpx;
		border-radius: 50%;
		display: flex;
		align-items: center;
		justify-content: center;
		font-size: 24rpx;
		font-weight: 700;
		color: rgba(255, 255, 255, 0.9);
		background: rgba(255, 255, 255, 0.14);
		box-shadow: inset 0 0 12rpx rgba(255, 255, 255, 0.12);
	}

	.sensor-icon-temperature {
		background: linear-gradient(135deg, rgba(112, 194, 255, 0.36), rgba(255, 160, 109, 0.26));
	}

	.sensor-icon-humidity {
		background: linear-gradient(135deg, rgba(126, 228, 255, 0.34), rgba(92, 204, 176, 0.26));
	}

	.sensor-icon-light {
		background: linear-gradient(135deg, rgba(255, 226, 123, 0.38), rgba(255, 170, 89, 0.26));
	}

	.sensor-icon-air {
		background: linear-gradient(135deg, rgba(191, 214, 225, 0.34), rgba(120, 145, 169, 0.24));
	}

	.sensor-icon-co {
		background: linear-gradient(135deg, rgba(255, 183, 104, 0.38), rgba(255, 111, 111, 0.28));
	}

	.sensor-center {
		flex: 1;
		min-width: 0;
	}

	.sensor-short-label {
		font-size: 18rpx;
		font-weight: 700;
		letter-spacing: 2rpx;
		color: rgba(238, 248, 255, 0.68);
	}

	.sensor-value {
		margin-top: 6rpx;
		font-size: 40rpx;
		line-height: 1;
		font-weight: 700;
		color: #ffffff;
	}

	.unit {
		margin-left: 6rpx;
		font-size: 22rpx;
		font-weight: 600;
		color: rgba(255, 255, 255, 0.85);
	}

	.sensor-label {
		margin-top: 10rpx;
		font-size: 22rpx;
		font-weight: 600;
		color: rgba(245, 251, 255, 0.92);
	}

	.sensor-side {
		width: 180rpx;
		padding: 12rpx 12rpx 10rpx;
		border-radius: 16rpx;
		background: rgba(255, 255, 255, 0.08);
	}

	.sensor-side-title {
		font-size: 18rpx;
		color: rgba(236, 247, 255, 0.74);
	}

	.sensor-side-value {
		margin-top: 4rpx;
		font-size: 22rpx;
		font-weight: 700;
		color: #ffffff;
	}

	.sensor-side-desc {
		margin-top: 6rpx;
		font-size: 18rpx;
		line-height: 1.4;
		color: rgba(236, 247, 255, 0.82);
	}

	.danger-badge {
		position: absolute;
		right: 14rpx;
		top: 14rpx;
		padding: 6rpx 14rpx;
		border-radius: 999rpx;
		font-size: 19rpx;
		font-weight: 700;
		color: #ffffff;
	}

	.danger-safe {
		background: rgba(64, 203, 143, 0.88);
	}

	.danger-idle {
		background: rgba(143, 163, 178, 0.72);
	}

	.danger-idle {
		background: rgba(143, 163, 178, 0.72);
	}

	.danger-mid {
		background: rgba(255, 170, 62, 0.92);
	}

	.danger-high {
		background: rgba(255, 84, 84, 0.94);
	}

	.flash-card {
		animation: sensor-breathe 1.8s ease-in-out infinite;
	}

	@keyframes sensor-breathe {
		0% {
			transform: scale(1);
			box-shadow: 0 0 0 rgba(255, 255, 255, 0.08), inset 0 0 0 2rpx rgba(255, 255, 255, 0.04);
		}
		50% {
			transform: scale(1.015);
			box-shadow: 0 0 32rpx rgba(255, 112, 112, 0.42), inset 0 0 0 2rpx rgba(255, 255, 255, 0.14);
		}
		100% {
			transform: scale(1);
			box-shadow: 0 0 0 rgba(255, 255, 255, 0.08), inset 0 0 0 2rpx rgba(255, 255, 255, 0.04);
		}
	}

	.popup-mask {
		position: fixed;
		left: 0;
		top: 0;
		right: 0;
		bottom: 0;
		z-index: 99;
		display: flex;
		align-items: center;
		justify-content: center;
		padding: 32rpx;
		background: rgba(17, 24, 20, 0.45);
	}

	.popup-card {
		width: 100%;
		padding: 24rpx;
		border-radius: 22rpx;
		background: #f9fcfb;
		box-shadow: 0 18rpx 48rpx rgba(0, 0, 0, 0.16);
	}

	.popup-title {
		margin-bottom: 16rpx;
		font-size: 30rpx;
		font-weight: 700;
		color: #1e3a2d;
	}

	.field-input {
		height: 76rpx;
		margin-bottom: 12rpx;
		padding: 0 20rpx;
		border-radius: 16rpx;
		background: #f3f7f4;
		font-size: 26rpx;
		color: #223129;
	}

	.popup-actions {
		margin-top: 8rpx;
	}

	.pressable {
		transition: transform 0.18s ease, opacity 0.18s ease, box-shadow 0.18s ease;
	}

	.pressable-hover {
		transform: scale(0.96);
		opacity: 0.9;
	}

	.pressable-card {
		transition: transform 0.18s ease, filter 0.18s ease, box-shadow 0.18s ease;
	}

	.pressable-card-hover {
		transform: scale(0.975);
		filter: brightness(1.08);
	}

	.button-hover {
		opacity: 0.88;
		transform: scale(0.98);
	}

	.meta-popup {
		background: #f6fbf8;
	}

	.popup-value {
		padding: 16rpx;
		border-radius: 16rpx;
		background: #edf5f0;
		color: #264135;
	}

	.button-row {
		margin-top: 12rpx;
	}

	button {
		margin-top: 12rpx;
		transition: transform 0.18s ease, opacity 0.18s ease;
	}
</style>
