package com.example.gpu_optimize;

import androidx.appcompat.app.AppCompatActivity;

import android.os.Bundle;
import android.widget.TextView;

import com.example.gpu_optimize.databinding.ActivityMainBinding;

public class MainActivity extends AppCompatActivity
{

    // Used to load the 'gpu_optimize' library on application startup.
    static {
        System.loadLibrary("maxtrix_multiplication");
    }

    private ActivityMainBinding binding;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        binding = ActivityMainBinding.inflate(getLayoutInflater());
        setContentView(binding.getRoot());
        runMatrixTest();

    }
    public native void runMatrixTest();
}