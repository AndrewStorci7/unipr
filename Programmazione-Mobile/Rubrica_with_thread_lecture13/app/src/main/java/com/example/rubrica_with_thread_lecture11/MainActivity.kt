package com.example.rubrica_with_thread_lecture11

import PeopleDAO
import Person
import android.os.Bundle
import android.view.View
import android.widget.Button
import android.widget.EditText
import androidx.activity.enableEdgeToEdge
import androidx.appcompat.app.AppCompatActivity
import androidx.core.view.ViewCompat
import androidx.core.view.WindowInsetsCompat
import android.util.Log


class MainActivity : AppCompatActivity() {
    private fun myBackgroundTask(p: Person,DAO: PeopleDAO){
        Thread(Runnable {
            DAO.insert(p)
            val result = DAO.getAll()
            for (e in result){
                Log.i("gfl", e.surname.toString())
            }

        }).start()
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        setContentView(R.layout.activity_main)

        val saveButton: Button = findViewById(R.id.save)
        val nameView: EditText = findViewById(R.id.name)
        val lastnameView: EditText = findViewById(R.id.lastname)
        val telView: EditText = findViewById(R.id.telephone)

        //Create an instance for the DAO
        val dbDAO = PeopleDatabase.getInstance(application).getDao()


        saveButton.setOnClickListener(object : View.OnClickListener {
            override fun onClick(v: View) {
                val newPerson = Person(
                    name = nameView.text.toString(),
                    surname = lastnameView.text.toString(),
                    tel = telView.text.toString()
                )
                myBackgroundTask(newPerson,dbDAO)
            }
        })

    }

}
