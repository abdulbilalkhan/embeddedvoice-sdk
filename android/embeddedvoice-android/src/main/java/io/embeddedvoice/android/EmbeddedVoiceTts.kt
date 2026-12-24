package io.embeddedvoice.android

import android.content.Context
import android.os.Bundle
import android.speech.tts.TextToSpeech
import android.speech.tts.UtteranceProgressListener
import java.util.Locale
import java.util.UUID
import java.util.concurrent.atomic.AtomicBoolean

/**
 * Thin Android system-TTS adapter for POS applications.
 *
 * Initialization is asynchronous. Call [initialize] and wait for [Listener.onReady]
 * before calling [speak]. The host application owns runtime audio-focus policy.
 */
class EmbeddedVoiceTts(
    context: Context,
    private val listener: Listener
) : AutoCloseable {

    interface Listener {
        fun onReady()
        fun onInitializationError(status: Int)
        fun onStarted(utteranceId: String) {}
        fun onCompleted(utteranceId: String) {}
        fun onError(utteranceId: String, errorCode: Int?) {}
    }

    private val closed = AtomicBoolean(false)
    @Volatile private var ready = false
    @Volatile private var engine: TextToSpeech? = null

    init {
        engine = TextToSpeech(context.applicationContext) { status ->
            if (closed.get()) return@TextToSpeech
            if (status == TextToSpeech.SUCCESS) {
                engine?.setOnUtteranceProgressListener(object : UtteranceProgressListener() {
                    override fun onStart(utteranceId: String) {
                        listener.onStarted(utteranceId)
                    }
                    override fun onDone(utteranceId: String) {
                        listener.onCompleted(utteranceId)
                    }
                    @Deprecated("Deprecated by Android")
                    override fun onError(utteranceId: String) {
                        listener.onError(utteranceId, null)
                    }
                    override fun onError(utteranceId: String, errorCode: Int) {
                        listener.onError(utteranceId, errorCode)
                    }
                })
                ready = true
                listener.onReady()
            } else {
                listener.onInitializationError(status)
            }
        }
    }

    fun isReady(): Boolean = ready && !closed.get()

    fun setLanguage(locale: Locale): Int {
        val tts = engine ?: return TextToSpeech.ERROR
        if (!isReady()) return TextToSpeech.ERROR
        return tts.setLanguage(locale)
    }

    fun setSpeechRate(rate: Float): Int {
        require(rate > 0f)
        val tts = engine ?: return TextToSpeech.ERROR
        if (!isReady()) return TextToSpeech.ERROR
        return tts.setSpeechRate(rate)
    }

    /** Enqueues speech and returns its unique utterance ID, or null if not ready. */
    fun speak(text: String, flush: Boolean = false, utteranceId: String = UUID.randomUUID().toString()): String? {
        require(text.isNotBlank())
        val tts = engine ?: return null
        if (!isReady()) return null
        val mode = if (flush) TextToSpeech.QUEUE_FLUSH else TextToSpeech.QUEUE_ADD
        val result = tts.speak(text, mode, Bundle(), utteranceId)
        return if (result == TextToSpeech.SUCCESS) utteranceId else null
    }

    fun stop(): Int = engine?.stop() ?: TextToSpeech.ERROR

    override fun close() {
        if (!closed.compareAndSet(false, true)) return
        ready = false
        engine?.stop()
        engine?.shutdown()
        engine = null
    }
}
