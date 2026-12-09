package com.example.compose1

import Person
import PersonDatabase
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.Button
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Scaffold
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.tooling.preview.Preview
import androidx.compose.ui.unit.dp
import com.example.compose1.ui.theme.ComposeExample1Theme
import androidx.compose.runtime.getValue
import androidx.compose.runtime.setValue

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge()

        val dbDAO = PersonDatabase.getInstance(application).getDao()
        val newPerson = Person(name = "Andrea", surname = "Storci", number = "12345")
        dbDAO.insert(newPerson)

        setContent {
            ComposeExample1Theme {
                Surface(modifier = Modifier.fillMaxSize()) {
                    MyApp(
                        // modifier = Modifier.padding()
                    )
                }
            }
        }


    }
}

@Composable
fun Greetings(
    modifier: Modifier = Modifier,
    names: List<String> = listOf("Prova", "Ciao")
) {
    Column(modifier = modifier.padding(vertical = 4.dp)) {
        for (name in names) {
            Text(text = name)
        }
    }
}

@Preview(showBackground = true)
@Composable
fun GreetingPreview() {
    ComposeExample1Theme {
        Greetings(names = listOf("Android"))
    }
}

@Composable
fun MyApp(modifier: Modifier = Modifier) {

    var showOnboarding by remember { mutableStateOf(true) }

    Surface(modifier = modifier) {
        if (showOnboarding) {
            OnBoardingScreen(
                onContinueClick = { showOnboarding = false },
                modifier = modifier
            )
        } else {
            Greetings()
        }
    }
}

@Composable
fun OnBoardingScreen(
    onContinueClick: () -> Unit,
    modifier: Modifier = Modifier
) {
    Column(
        modifier = modifier.fillMaxSize(),
        verticalArrangement = Arrangement.Center,
        horizontalAlignment = Alignment.CenterHorizontally
    ) {
        Text(text = "Welcome to the Basics Codelab!")
        Button(
            modifier = Modifier.padding(vertical = 24.dp),
            onClick = onContinueClick
        ) {
            Text(text = "Continue")
        }
    }
}