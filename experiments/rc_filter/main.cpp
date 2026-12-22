/* Boilerplate taken from the miniaudio example:
https://miniaud.io/docs/examples/simple_playback_sine.html */

#define MA_NO_DECODING
#define MA_NO_ENCODING
#include "miniaudio.h"

#include <stdio.h>

#include <cmath>

#include "wdf/adaptors.hpp"
#include "wdf/one_ports.hpp"

#define DEVICE_FORMAT ma_format_f32
#define DEVICE_CHANNELS 2
#define DEVICE_SAMPLE_RATE 48000

class RcFilter {
private:
    double m_fs;
    Resistor m_r1;
    CapacitorBilinearTransform m_c1;
    Series3Port m_s1{m_r1, m_c1};
    IdealVoltageSource m_vs{m_s1}; // root Vs -> S1 -> ...

public:
    RcFilter(double fs, double r1_resistance_ohms, double c1_capacitance_farads)
        : m_fs(fs), m_r1(r1_resistance_ohms), m_c1(fs, c1_capacitance_farads) {};

    double process_sample(double x) {
        m_vs.set_emf(x);
        m_vs.update_incident(m_s1.update_reflected());
        m_s1.update_incident(m_vs.update_reflected());

        return m_c1.voltage();
    }
};

const double R = 1e3;
const double C = 150e-9;

RcFilter filter_by_channel[] = {
    RcFilter{DEVICE_SAMPLE_RATE, R, C}, RcFilter{DEVICE_SAMPLE_RATE, R, C}
};

bool should_process_samples = true;

void data_callback(
    ma_device* p_device, void* p_output, const void* p_input, ma_uint32 frame_count
) {
    ma_waveform_read_pcm_frames((ma_waveform*)p_device->pUserData, p_output, frame_count, NULL);

    if (!should_process_samples) {
        return;
    }

    ma_uint32 channels = p_device->playback.channels;

    // note: interleaved audio (L,R, L,R, L,R)
    for (int frame = 0; frame < frame_count; frame++) {
        for (int c = 0; c < channels; c++) {
            float* p_output_f32 = static_cast<float*>(p_output);
            float x = p_output_f32[frame * channels + c];
            p_output_f32[frame * channels + c] = filter_by_channel[c].process_sample(x);
        }
    }
}

int main(int argc, char** argv) {
    ma_waveform waveform;
    ma_device_config deviceConfig;
    ma_device device;
    ma_waveform_config waveformConfig;

    deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format = DEVICE_FORMAT;
    deviceConfig.playback.channels = DEVICE_CHANNELS;
    deviceConfig.sampleRate = DEVICE_SAMPLE_RATE;
    deviceConfig.dataCallback = data_callback;
    deviceConfig.pUserData = &waveform;

    if (ma_device_init(NULL, &deviceConfig, &device) != MA_SUCCESS) {
        printf("Failed to open playback device.\n");
        return -4;
    }

    printf("Device Name: %s\n", device.playback.name);

    waveformConfig = ma_waveform_config_init(
        device.playback.format, device.playback.channels, device.sampleRate,
        ma_waveform_type_sawtooth, 0.2, 440
    );
    ma_waveform_init(&waveformConfig, &waveform);

    if (ma_device_start(&device) != MA_SUCCESS) {
        printf("Failed to start playback device.\n");
        ma_device_uninit(&device);
        return -5;
    }

    printf("Playing sawtooth WITH filter\n");
    printf("Press Enter to turn off filter...\n");
    getchar();

    should_process_samples = false;

    printf("Playing sawtooth WITHOUT filter\n");
    printf("Press Enter to quit...\n");
    getchar();

    ma_device_uninit(&device);
    ma_waveform_uninit(
        &waveform
    ); /* Uninitialize the waveform after the device so we don't pull it from under the
          device while it's being reference in the data callback. */

    (void)argc;
    (void)argv;
    return 0;
}
